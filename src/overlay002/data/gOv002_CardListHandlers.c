/* gOv002_CardListHandlers: which cards an effect offers in a list.
 * Sorted by card number; Ov002_FindCardListHandlerIndex searches it. */
#include "game/ov002_card_tables.h"

extern CardListFunction Ov002_ListCardsForSangan;
extern CardListFunction Ov002_ListCardsForGraveTraps;
extern CardListFunction Ov002_ListCardsForBigEye;
extern CardListFunction Ov002_ListCardsForNamedHandOrDeckSummon;
extern CardListFunction Ov002_ListCardsForGravePolymerization;
extern CardListFunction Ov002_ListCardsForDirectFusionSummons;
extern CardListFunction Ov002_ListCardsForEntireExtraDeck;
extern CardListFunction Ov002_ListCardsForNamedDeckSearch;
extern CardListFunction Ov002_ListCardsForGraveSpellRecovery;
extern CardListFunction Ov002_ListCardsForWitchOfTheBlackForest;
extern CardListFunction Ov002_ListCardsForEitherNamedGraveSummon;
extern CardListFunction Ov002_ListCardsForSameTypeHandSummon;
extern CardListFunction Ov002_ListCardsForUnmarkedDeckParasite;
extern CardListFunction Ov002_ListCardsForNamedDeckSummon;
extern CardListFunction Ov002_ListCardsForDragonHandSummon;
extern CardListFunction Ov002_ListCardsForHandOrFieldFusion;
extern CardListFunction Ov002_ListCardsForRevivalFromEitherGrave;
extern CardListFunction Ov002_ListCardsForOpponentGraveMonsters;
extern CardListFunction Ov002_ListCardsForAncientTelescope;
extern CardListFunction Ov002_ListCardsForSoulRelease;
extern CardListFunction Ov002_ListCardsForLastWill;
extern CardListFunction Ov002_ListCardsForPainfulChoice;
extern CardListFunction Ov002_ListCardsForSettableDeckSpellsAndTraps;
extern CardListFunction Ov002_ListCardsForGraverobber;
extern CardListFunction Ov002_ListCardsForAttributeSummonUpTo1500Atk;
extern CardListFunction Ov002_ListCardsForDeckFrameTwoMonsters;
extern CardListFunction Ov002_ListCardsForDeckSummonByExactId;
extern CardListFunction Ov002_ListCardsForDeckRitualSpells;
extern CardListFunction Ov002_ListCardsForDustTornado;
extern CardListFunction Ov002_ListCardsForOwnGraveRevival;
extern CardListFunction Ov002_ListCardsForOtherGraveRevival;
extern CardListFunction Ov002_ListCardsForBackupSoldier;
extern CardListFunction Ov002_ListCardsForSerpentinePrincess;
extern CardListFunction Ov002_ListCardsForChosenOne;
extern CardListFunction Ov002_ListCardsForBattleLossesThisTurn;
extern CardListFunction Ov002_ListCardsForRevivableFusionMaterials;
extern CardListFunction Ov002_ListCardsForInsectImitation;
extern CardListFunction Ov002_ListCardsForOpponentGraveByAttribute;
extern CardListFunction Ov002_ListCardsForEntireDeckAndGrave;
extern CardListFunction Ov002_ListCardsForGraveBeastRevival;
extern CardListFunction Ov002_ListCardsForFlaggedGraveSpells;
extern CardListFunction Ov002_ListCardsForNamedHandSummon;
extern CardListFunction Ov002_ListCardsForOwnGraveMonsters;
extern CardListFunction Ov002_ListCardsForSameTypeGraveCards;
extern CardListFunction Ov002_ListCardsForExactIdInHandOrDeck;
extern CardListFunction Ov002_ListCardsForDarkSage;
extern CardListFunction Ov002_ListCardsForCathedralOfNobles;
extern CardListFunction Ov002_ListCardsForFoolishBurial;
extern CardListFunction Ov002_ListCardsForSameAttributeGraveMonsters;
extern CardListFunction Ov002_ListCardsForGraveStatusTwo;
extern CardListFunction Ov002_ListCardsForSkullLair;
extern CardListFunction Ov002_ListCardsForMiracleDig;
extern CardListFunction Ov002_ListCardsForRopeOfLife;
extern CardListFunction Ov002_ListCardsForDramaticRescue;
extern CardListFunction Ov002_ListCardsForThePuppetMagicOfDarkRuler;
extern CardListFunction Ov002_ListCardsForHandSummonUpToLevelFour;
extern CardListFunction Ov002_ListCardsForDeckWarriorsUpToLevelFour;
extern CardListFunction Ov002_ListCardsForTheWarriorReturningAlive;
extern CardListFunction Ov002_ListCardsForSameTypeHandCost;
extern CardListFunction Ov002_ListCardsForEntireOwnGrave;
extern CardListFunction Ov002_ListCardsForAgido;
extern CardListFunction Ov002_ListCardsForNormalGraveRevival;
extern CardListFunction Ov002_ListCardsForOwnDeckTop;
extern CardListFunction Ov002_ListCardsForPairedExtraDeckSummon;
extern CardListFunction Ov002_ListCardsForEntireOpponentGrave;
extern CardListFunction Ov002_ListCardsForLastTurn;
extern CardListFunction Ov002_ListCardsForDeclaredDeckKind;
extern CardListFunction Ov002_ListCardsForPyramidTurtle;
extern CardListFunction Ov002_ListCardsForDeckSpells;
extern CardListFunction Ov002_ListCardsForBookOfLife;
extern CardListFunction Ov002_ListCardsForCallOfTheMummy;
extern CardListFunction Ov002_ListCardsForToonTableOfContents;
extern CardListFunction Ov002_ListCardsForSameTypeGraveRevival;
extern CardListFunction Ov002_ListCardsForOtherPlantGraveRevival;
extern CardListFunction Ov002_ListCardsForHiddenSoldiers;
extern CardListFunction Ov002_ListCardsForLevelFourHandSummon;
extern CardListFunction Ov002_ListCardsForSameNameDeckSummon;
extern CardListFunction Ov002_ListCardsForGravekeepersUpTo1500Atk;
extern CardListFunction Ov002_ListCardsForACatOfIllOmen;
extern CardListFunction Ov002_ListCardsForDeckExceptMarkedParasite;
extern CardListFunction Ov002_ListCardsForDeckFieldSpells;
extern CardListFunction Ov002_ListCardsForMetamorphosis;
extern CardListFunction Ov002_ListCardsForGravekeeperRevival;
extern CardListFunction Ov002_ListCardsForRopeOfSpirit;
extern CardListFunction Ov002_ListCardsForDeckZombiesUpTo1200Def;
extern CardListFunction Ov002_ListCardsForFrontlineBase;
extern CardListFunction Ov002_ListCardsForOpponentGraveRevival;
extern CardListFunction Ov002_ListCardsForTributeDoll;
extern CardListFunction Ov002_ListCardsForNamedDeckGraveOrHandSummon;
extern CardListFunction Ov002_ListCardsForApprenticeMagician;
extern CardListFunction Ov002_ListCardsForGraveSpellsForOpponentPick;
extern CardListFunction Ov002_ListCardsForMagicalScientist;
extern CardListFunction Ov002_ListCardsForEmblemOfDragonDestroyer;
extern CardListFunction Ov002_ListCardsForTopThreeDeckCards;
extern CardListFunction Ov002_ListCardsForOpponentDeckTop;
extern CardListFunction Ov002_ListCardsForFairyOfTheSpring;
extern CardListFunction Ov002_ListCardsForArsenalRobber;
extern CardListFunction Ov002_ListCardsForMagicalDimension;
extern CardListFunction Ov002_ListCardsForDarkScorpionMeanaeTheThorn;
extern CardListFunction Ov002_ListCardsForDeckEquipSpells;
extern CardListFunction Ov002_ListCardsForPandemonium;
extern CardListFunction Ov002_ListCardsForArchfiendsRoar;
extern CardListFunction Ov002_ListCardsForRayOfHope;
extern CardListFunction Ov002_ListCardsForNormalHandMonsters;
extern CardListFunction Ov002_ListCardsForMonstersInBothGraves;
extern CardListFunction Ov002_ListCardsForOwnGraveSpells;
extern CardListFunction Ov002_ListCardsForLightOrDarkGraveCost;
extern CardListFunction Ov002_ListCardsForRecycle;
extern CardListFunction Ov002_ListCardsForPrimalSeed;
extern CardListFunction Ov002_ListCardsForVisibleRemovedSummons;
extern CardListFunction Ov002_ListCardsForManjuOfTheTenThousandHands;
extern CardListFunction Ov002_ListCardsForSalvage;
extern CardListFunction Ov002_ListCardsForDinosaurHandSummon;
extern CardListFunction Ov002_ListCardsForJadeInsectWhistle;
extern CardListFunction Ov002_ListCardsForSameAttributeHandCost;
extern CardListFunction Ov002_ListGuardiansInDeck;
extern CardListFunction Ov002_ListCardsForGraveEquipsForSlot;
extern CardListFunction Ov002_ListCardsForPotOfGreedHandCost;
extern CardListFunction Ov002_ListCardsForMonsterGate;
extern CardListFunction Ov002_ListCardsForLightMonsterHandCost;
extern CardListFunction Ov002_ListCardsForNinjitsuArtOfTransformation;
extern CardListFunction Ov002_ListCardsForBeckoningLight;
extern CardListFunction Ov002_ListCardsForSpiritOfThePharaoh;
extern CardListFunction Ov002_ListCardsForGraveContinuousSpells;
extern CardListFunction Ov002_ListCardsForNormalRevivalUpToLevelThree;
extern CardListFunction Ov002_ListCardsForDeckNormalsUpToLevelThree;
extern CardListFunction Ov002_ListCardsForNightAssailant;
extern CardListFunction Ov002_ListCardsForSoulReversal;
extern CardListFunction Ov002_ListCardsForHumanWaveTactics;
extern CardListFunction Ov002_ListCardsForTheFirstSarcophagus;
extern CardListFunction Ov002_ListCardsForTypeSummonUpTo1500Atk;
extern CardListFunction Ov002_ListCardsForDarkFactoryOfMassProduction;
extern CardListFunction Ov002_ListCardsForAbyssalDesignator;
extern CardListFunction Ov002_ListCardsForTheGraveyardInTheFourthDimension;
extern CardListFunction Ov002_ListCardsForTwoManCellBattle;
extern CardListFunction Ov002_ListCardsForBigWaveSmallWave;
extern CardListFunction Ov002_ListCardsForMagiciansCircle;
extern CardListFunction Ov002_ListCardsForNamedGraveGroupSummon;
extern CardListFunction Ov002_ListCardsForMonsterReincarnation;
extern CardListFunction Ov002_ListCardsForLightenTheLoad;
extern CardListFunction Ov002_ListCardsForGraveBeasts;
extern CardListFunction Ov002_ListCardsForSameAttributeTributeFusion;
extern CardListFunction Ov002_ListCardsForDeckBeastsUpToLevelThree;
extern CardListFunction Ov002_ListCardsForGraveToDeckTop;
extern CardListFunction Ov002_ListCardsForCentrifugalField;
extern CardListFunction Ov002_ListCardsForFulfillmentOfTheContract;
extern CardListFunction Ov002_ListCardsForReFusion;
extern CardListFunction Ov002_ListCardsForBeastSoulSwap;
extern CardListFunction Ov002_ListCardsForVampireGenesis;
extern CardListFunction Ov002_ListCardsForOtherHandGroupMember;
extern CardListFunction Ov002_ListCardsForOtherGraveSkullServants;
extern CardListFunction Ov002_ListCardsForDoubleAttack;
extern CardListFunction Ov002_ListCardsForBatteryCharger;
extern CardListFunction Ov002_ListCardsForHeroSignal;
extern CardListFunction Ov002_ListCardsForLevelConversionLab;
extern CardListFunction Ov002_ListCardsForRockBombardment;
extern CardListFunction Ov002_ListCardsForWroughtweiler;
extern CardListFunction Ov002_ListAllCardsInGrave;
extern CardListFunction Ov002_ListCardsForPowerBond;
extern CardListFunction Ov002_ListCardsForLevelFourDeckSummon;
extern CardListFunction Ov002_ListCardsForBubbleShuffle;
extern CardListFunction Ov002_ListCardsForFusionRecovery;
extern CardListFunction Ov002_ListCardsForHeroFusionAndMaterials;
extern CardListFunction Ov002_ListCardsForDragonsMirror;
extern CardListFunction Ov002_ListCardsForSpiritualEarthArtKurogane;
extern CardListFunction Ov002_ListCardsForARivalAppears;
extern CardListFunction Ov002_ListCardsForActivatableGraveTraps;
extern CardListFunction Ov002_ListCardsForGraveEquipsForWarriors;
extern CardListFunction Ov002_ListCardsForTypeAndAttribute1500AtkMax;
extern CardListFunction Ov002_ListCardsForDivineSwordPhoenixBlade;
extern CardListFunction Ov002_ListCardsForLevelModulation;
extern CardListFunction Ov002_ListCardsForWaterDragon;
extern CardListFunction Ov002_ListDeckSet1961MonstersUpToLevel4;
extern CardListFunction Ov002_ListCardsForPotOfAvarice;
extern CardListFunction Ov002_ListCardsForCard6514;
extern CardListFunction Ov002_ListRevivableSet1961Monsters;
extern CardListFunction Ov002_ListGraveSet1961Monsters;
extern CardListFunction Ov002_ListCardsForRollOut;
extern CardListFunction Ov002_ListCardsForArmedChanger;
extern CardListFunction Ov002_ListCardsForMagicalMallet;
extern CardListFunction Ov002_ListCardsForInfernoRecklessSummon;
extern CardListFunction Ov002_ListCardsForWhiteHornsD;
extern CardListFunction Ov002_ListCardsForMagnetCircleLV2;
extern CardListFunction Ov002_ListCardsForAncientGearFactory;
extern CardListFunction Ov002_ListCardsForAncientGearDrill;
extern CardListFunction Ov002_ListCardsForDamageCondenser;
extern CardListFunction Ov002_ListCardsForSameTypeSearchUpTo1500Atk;
extern CardListFunction Ov002_ListCardsForSymbolOfHeritage;
extern CardListFunction Ov002_ListCardsForSameNameDeckOrExtra;
extern CardListFunction Ov002_ListCardsForKuribohOrWingedKuriboh;
extern CardListFunction Ov002_ListCardsForDestinyHeroCaptainTenacious;
extern CardListFunction Ov002_ListCardsForDestinyHeroDreadmaster;
extern CardListFunction Ov002_ListCardsForDeckElementalHeroes;
extern CardListFunction Ov002_ListCardsForOOversoul;
extern CardListFunction Ov002_ListCardsForHEROFlash;
extern CardListFunction Ov002_ListCardsForDestinySignal;
extern CardListFunction Ov002_ListCardsForDTime;
extern CardListFunction Ov002_ListType17HandMonsterGoingToGrave;
extern CardListFunction Ov002_ListCardsForVisibleRemovedSameType;
extern CardListFunction Ov002_ListCardsForSameAttributeHandSummon;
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
extern CardListFunction Ov002_ListCardsForCard6807;
extern CardListFunction Ov002_ListCardsForCard6808;
extern CardListFunction Ov002_ListCardsForFossilExcavation;
extern CardListFunction Ov002_ListCardsForSurvivalInstinct;
extern CardListFunction Ov002_ListCardsForSeismicShockwave;
extern CardListFunction Ov002_ListCardsForGraveDragonsUpToLevelThree;
extern CardListFunction Ov002_ListCardsForCyberdarkDragon;
extern CardListFunction Ov002_ListCardsForRitualForegone;
extern CardListFunction Ov002_ListCardsForInstantFusion;
extern CardListFunction Ov002_ListCardsForLevelDown;
extern CardListFunction Ov002_ListCardsForAncientGearWorkshop;
extern CardListFunction Ov002_ListCardsForBurialFromADifferentDimension;
extern CardListFunction Ov002_ListCardsForReturnSoul;
extern CardListFunction Ov002_ListCardsForDestinyDraw;
extern CardListFunction Ov002_ListCardsForOverDestiny;
extern CardListFunction Ov002_ListCardsForNormalHandSummonLevelFiveUp;
extern CardListFunction Ov002_ListCardsForEntireSelectedArea;
extern CardListFunction Ov002_ListCardsForAvailableAreaActions;

CardListEntry gOv002_CardListHandlers[391] = {
    { 0x0fb6, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x0fd6, Ov002_ListCardsForSangan },
    { 0x100c, Ov002_ListCardsForGraveTraps },
    { 0x1051, Ov002_ListCardsForBigEye },
    { 0x10e4, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1138, Ov002_ListCardsForGravePolymerization },
    { 0x114a, Ov002_ListCardsForDirectFusionSummons },
    { 0x114f, Ov002_ListCardsForNamedDeckSearch },
    { 0x1152, Ov002_ListCardsForGraveSpellRecovery },
    { 0x11a0, Ov002_ListCardsForEntireExtraDeck },
    { 0x11e4, Ov002_ListCardsForWitchOfTheBlackForest },
    { 0x1232, Ov002_ListCardsForNamedDeckSummon },
    { 0x1293, Ov002_ListCardsForNamedDeckSearch },
    { 0x1294, Ov002_ListCardsForEitherNamedGraveSummon },
    { 0x12a4, Ov002_ListCardsForSameTypeHandSummon },
    { 0x12a7, Ov002_ListCardsForUnmarkedDeckParasite },
    { 0x12ca, Ov002_ListCardsForDragonHandSummon },
    { 0x12de, Ov002_ListCardsForNamedDeckSummon },
    { 0x12e5, Ov002_ListCardsForHandOrFieldFusion },
    { 0x12ea, Ov002_ListCardsForRevivalFromEitherGrave },
    { 0x12ed, Ov002_ListCardsForOpponentGraveMonsters },
    { 0x12f4, Ov002_ListCardsForAncientTelescope },
    { 0x12f9, Ov002_ListCardsForSoulRelease },
    { 0x1303, Ov002_ListCardsForHandOrFieldFusion },
    { 0x1308, Ov002_ListCardsForNamedDeckSearch },
    { 0x1315, Ov002_ListCardsForLastWill },
    { 0x132f, Ov002_ListCardsForPainfulChoice },
    { 0x1333, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x1334, Ov002_ListCardsForDeckFrameTwoMonsters },
    { 0x1335, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x1339, Ov002_ListCardsForDeckSummonByExactId },
    { 0x133a, Ov002_ListCardsForDeckSummonByExactId },
    { 0x133b, Ov002_ListCardsForOtherGraveRevival },
    { 0x133c, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x133e, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x133f, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x1341, Ov002_ListCardsForDeckRitualSpells },
    { 0x1342, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x1359, Ov002_ListCardsForBackupSoldier },
    { 0x135b, Ov002_ListCardsForHandSummonUpToLevelFour },
    { 0x1362, Ov002_ListCardsForSettableDeckSpellsAndTraps },
    { 0x1365, Ov002_ListCardsForOwnGraveRevival },
    { 0x1366, Ov002_ListCardsForOwnGraveRevival },
    { 0x136a, Ov002_ListCardsForDeckSummonByExactId },
    { 0x1379, Ov002_ListCardsForGraverobber },
    { 0x137c, Ov002_ListCardsForDustTornado },
    { 0x137d, Ov002_ListCardsForOwnGraveRevival },
    { 0x139d, Ov002_ListCardsForNamedDeckSearch },
    { 0x13a1, Ov002_ListCardsForSerpentinePrincess },
    { 0x13ed, Ov002_ListCardsForChosenOne },
    { 0x13f5, Ov002_ListCardsForBattleLossesThisTurn },
    { 0x13fe, Ov002_ListCardsForRevivableFusionMaterials },
    { 0x140b, Ov002_ListCardsForInsectImitation },
    { 0x143d, Ov002_ListCardsForOpponentGraveByAttribute },
    { 0x1445, Ov002_ListCardsForEntireDeckAndGrave },
    { 0x1446, Ov002_ListCardsForGraveBeastRevival },
    { 0x1449, Ov002_ListCardsForBattleLossesThisTurn },
    { 0x144c, Ov002_ListCardsForBattleLossesThisTurn },
    { 0x1452, Ov002_ListCardsForFlaggedGraveSpells },
    { 0x1457, Ov002_ListCardsForBattleLossesThisTurn },
    { 0x1466, Ov002_ListCardsForSameTypeGraveCards },
    { 0x1468, Ov002_ListCardsForExactIdInHandOrDeck },
    { 0x146e, Ov002_ListCardsForDarkSage },
    { 0x146f, Ov002_ListCardsForCathedralOfNobles },
    { 0x1474, Ov002_ListCardsForFoolishBurial },
    { 0x1476, Ov002_ListCardsForNamedHandSummon },
    { 0x1480, Ov002_ListCardsForOpponentGraveMonsters },
    { 0x1481, Ov002_ListCardsForDirectFusionSummons },
    { 0x1482, Ov002_ListCardsForOwnGraveMonsters },
    { 0x1483, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1484, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1485, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1486, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1487, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1488, Ov002_ListCardsForOwnGraveRevival },
    { 0x148b, Ov002_ListCardsForGraveStatusTwo },
    { 0x1490, Ov002_ListCardsForSkullLair },
    { 0x149c, Ov002_ListCardsForHandOrFieldFusion },
    { 0x149e, Ov002_ListCardsForMiracleDig },
    { 0x14a7, Ov002_ListCardsForRopeOfLife },
    { 0x14b3, Ov002_ListCardsForDramaticRescue },
    { 0x14ba, Ov002_ListCardsForDeckSummonByExactId },
    { 0x14c1, Ov002_ListCardsForThePuppetMagicOfDarkRuler },
    { 0x14c2, Ov002_ListCardsForOpponentGraveMonsters },
    { 0x14c4, Ov002_ListCardsForDeckWarriorsUpToLevelFour },
    { 0x14c6, Ov002_ListCardsForHandSummonUpToLevelFour },
    { 0x14d0, Ov002_ListCardsForDeckWarriorsUpToLevelFour },
    { 0x14d2, Ov002_ListCardsForTheWarriorReturningAlive },
    { 0x14d7, Ov002_ListCardsForSameTypeHandCost },
    { 0x14dd, Ov002_ListCardsForDeckSummonByExactId },
    { 0x14e7, Ov002_ListCardsForEntireOpponentGrave },
    { 0x14ea, Ov002_ListCardsForGraveSpellRecovery },
    { 0x14ee, Ov002_ListCardsForDeckSpells },
    { 0x14ef, Ov002_ListCardsForEntireOwnGrave },
    { 0x14f6, Ov002_ListCardsForAgido },
    { 0x14f7, Ov002_ListCardsForNormalGraveRevival },
    { 0x14fd, Ov002_ListCardsForOwnDeckTop },
    { 0x1507, Ov002_ListCardsForPairedExtraDeckSummon },
    { 0x1508, Ov002_ListCardsForPairedExtraDeckSummon },
    { 0x1515, Ov002_ListCardsForEntireOpponentGrave },
    { 0x151e, Ov002_ListCardsForLastTurn },
    { 0x1522, Ov002_ListCardsForDeclaredDeckKind },
    { 0x1529, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x152f, Ov002_ListCardsForPyramidTurtle },
    { 0x1531, Ov002_ListCardsForDeckSpells },
    { 0x1534, Ov002_ListCardsForSameTypeGraveRevival },
    { 0x1536, Ov002_ListCardsForBookOfLife },
    { 0x153b, Ov002_ListCardsForCallOfTheMummy },
    { 0x1562, Ov002_ListCardsForToonTableOfContents },
    { 0x156a, Ov002_ListCardsForSameTypeGraveRevival },
    { 0x156d, Ov002_ListCardsForOtherPlantGraveRevival },
    { 0x1572, Ov002_ListCardsForHiddenSoldiers },
    { 0x1579, Ov002_ListCardsForLevelFourHandSummon },
    { 0x157a, Ov002_ListCardsForSameNameDeckSummon },
    { 0x1585, Ov002_ListCardsForGravekeepersUpTo1500Atk },
    { 0x158b, Ov002_ListCardsForGravekeeperRevival },
    { 0x1590, Ov002_ListCardsForACatOfIllOmen },
    { 0x1593, Ov002_ListCardsForDeckFieldSpells },
    { 0x159c, Ov002_ListCardsForDeckExceptMarkedParasite },
    { 0x15a1, Ov002_ListCardsForDeckFieldSpells },
    { 0x15a3, Ov002_ListCardsForMetamorphosis },
    { 0x15ac, Ov002_ListCardsForGravekeeperRevival },
    { 0x15b5, Ov002_ListCardsForRopeOfSpirit },
    { 0x15b6, Ov002_ListCardsForDeckSummonByExactId },
    { 0x15b9, Ov002_ListCardsForDeckZombiesUpTo1200Def },
    { 0x15bc, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x15d0, Ov002_ListCardsForNamedHandSummon },
    { 0x15d4, Ov002_ListCardsForNamedHandSummon },
    { 0x15dd, Ov002_ListCardsForEntireOpponentGrave },
    { 0x15e0, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x15e2, Ov002_ListCardsForFrontlineBase },
    { 0x15e6, Ov002_ListCardsForOpponentGraveRevival },
    { 0x15ed, Ov002_ListCardsForTributeDoll },
    { 0x1610, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x1611, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x1612, Ov002_ListCardsForApprenticeMagician },
    { 0x1616, Ov002_ListCardsForGraveSpellsForOpponentPick },
    { 0x1619, Ov002_ListCardsForMagicalScientist },
    { 0x1626, Ov002_ListCardsForNamedDeckSearch },
    { 0x1628, Ov002_ListCardsForOpponentDeckTop },
    { 0x1629, Ov002_ListCardsForEmblemOfDragonDestroyer },
    { 0x162c, Ov002_ListCardsForTopThreeDeckCards },
    { 0x1630, Ov002_ListCardsForGraveSpellRecovery },
    { 0x1631, Ov002_ListCardsForEitherNamedGraveSummon },
    { 0x1638, Ov002_ListCardsForGraveSpellRecovery },
    { 0x1642, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1647, Ov002_ListGuardiansInDeck },
    { 0x164a, Ov002_ListCardsForGraveEquipsForSlot },
    { 0x1656, Ov002_ListCardsForOpponentDeckTop },
    { 0x165a, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x165b, Ov002_ListCardsForNamedHandSummon },
    { 0x1664, Ov002_ListCardsForFairyOfTheSpring },
    { 0x166b, Ov002_ListCardsForArsenalRobber },
    { 0x1678, Ov002_ListCardsForMagicalDimension },
    { 0x167d, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x167e, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1686, Ov002_ListCardsForDarkScorpionMeanaeTheThorn },
    { 0x1689, Ov002_ListCardsForDeckEquipSpells },
    { 0x169f, Ov002_ListCardsForPandemonium },
    { 0x16a4, Ov002_ListCardsForArchfiendsRoar },
    { 0x16a8, Ov002_ListCardsForRayOfHope },
    { 0x16b9, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16bc, Ov002_ListCardsForGraveEquipsForSlot },
    { 0x16c0, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c1, Ov002_ListCardsForNormalHandMonsters },
    { 0x16c2, Ov002_ListCardsForMonstersInBothGraves },
    { 0x16c4, Ov002_ListCardsForOwnGraveSpells },
    { 0x16c5, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c6, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c7, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c8, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c9, Ov002_ListCardsForLightOrDarkGraveCost },
    { 0x16cb, Ov002_ListCardsForLightOrDarkGraveCost },
    { 0x16d5, Ov002_ListCardsForRecycle },
    { 0x16d6, Ov002_ListCardsForPrimalSeed },
    { 0x16d8, Ov002_ListCardsForVisibleRemovedSummons },
    { 0x16e4, Ov002_ListCardsForLightOrDarkGraveCost },
    { 0x16f6, Ov002_ListCardsForSameTypeHandSummon },
    { 0x16f8, Ov002_ListCardsForGraveSpellRecovery },
    { 0x16fd, Ov002_ListCardsForNamedHandSummon },
    { 0x170c, Ov002_ListCardsForManjuOfTheTenThousandHands },
    { 0x1712, Ov002_ListCardsForVisibleRemovedSummons },
    { 0x1713, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x1714, Ov002_ListCardsForSalvage },
    { 0x1715, Ov002_ListCardsForDinosaurHandSummon },
    { 0x1717, Ov002_ListCardsForJadeInsectWhistle },
    { 0x1727, Ov002_ListCardsForSameAttributeHandCost },
    { 0x1741, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1745, Ov002_ListCardsForGraveEquipsForSlot },
    { 0x1746, Ov002_ListCardsForDeclaredDeckKind },
    { 0x1748, Ov002_ListCardsForPotOfGreedHandCost },
    { 0x1754, Ov002_ListCardsForSameAttributeHandCost },
    { 0x1758, Ov002_ListCardsForLightMonsterHandCost },
    { 0x175c, Ov002_ListCardsForMonsterGate },
    { 0x1764, Ov002_ListCardsForLightMonsterHandCost },
    { 0x1768, Ov002_ListCardsForNinjitsuArtOfTransformation },
    { 0x1769, Ov002_ListCardsForBeckoningLight },
    { 0x1788, Ov002_ListCardsForSpiritOfThePharaoh },
    { 0x178a, Ov002_ListCardsForGraveTraps },
    { 0x178c, Ov002_ListCardsForGraveContinuousSpells },
    { 0x1795, Ov002_ListCardsForNormalRevivalUpToLevelThree },
    { 0x1796, Ov002_ListCardsForDeckNormalsUpToLevelThree },
    { 0x179a, Ov002_ListCardsForNightAssailant },
    { 0x17a2, Ov002_ListCardsForSoulReversal },
    { 0x17af, Ov002_ListCardsForTheFirstSarcophagus },
    { 0x17b2, Ov002_ListCardsForHumanWaveTactics },
    { 0x17b7, Ov002_ListCardsForNormalGraveRevival },
    { 0x17be, Ov002_ListCardsForVisibleRemovedSummons },
    { 0x17c3, Ov002_ListCardsForLevelFourHandSummon },
    { 0x17c5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17c9, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d1, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d2, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d3, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d7, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d8, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d9, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17da, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17dd, Ov002_ListCardsForNamedHandSummon },
    { 0x17e5, Ov002_ListCardsForTypeSummonUpTo1500Atk },
    { 0x17e6, Ov002_ListCardsForTypeSummonUpTo1500Atk },
    { 0x17f1, Ov002_ListCardsForDarkFactoryOfMassProduction },
    { 0x17f4, Ov002_ListCardsForAbyssalDesignator },
    { 0x17f5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17f7, Ov002_ListCardsForTheGraveyardInTheFourthDimension },
    { 0x17f8, Ov002_ListCardsForTwoManCellBattle },
    { 0x17f9, Ov002_ListCardsForBigWaveSmallWave },
    { 0x1807, Ov002_ListCardsForNamedDeckSearch },
    { 0x180b, Ov002_ListCardsForNamedDeckSearch },
    { 0x180c, Ov002_ListCardsForNamedDeckSearch },
    { 0x1811, Ov002_ListCardsForDeckExceptMarkedParasite },
    { 0x1812, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1814, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1817, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1818, Ov002_ListCardsForMagiciansCircle },
    { 0x1820, Ov002_ListCardsForOwnGraveRevival },
    { 0x1821, Ov002_ListCardsForNamedHandSummon },
    { 0x1822, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x183c, Ov002_ListCardsForOpponentGraveMonsters },
    { 0x183d, Ov002_ListCardsForNamedGraveGroupSummon },
    { 0x1845, Ov002_ListCardsForMonsterReincarnation },
    { 0x1847, Ov002_ListCardsForLightenTheLoad },
    { 0x184c, Ov002_ListCardsForTopThreeDeckCards },
    { 0x185d, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x185e, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1864, Ov002_ListCardsForGraveBeasts },
    { 0x1867, Ov002_ListCardsForDeckSummonByExactId },
    { 0x1870, Ov002_ListCardsForSameAttributeTributeFusion },
    { 0x1871, Ov002_ListCardsForSameAttributeTributeFusion },
    { 0x1872, Ov002_ListCardsForSameAttributeTributeFusion },
    { 0x1876, Ov002_ListCardsForDeckBeastsUpToLevelThree },
    { 0x1879, Ov002_ListCardsForDragonHandSummon },
    { 0x187a, Ov002_ListCardsForGraveToDeckTop },
    { 0x187e, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x187f, Ov002_ListCardsForCentrifugalField },
    { 0x1880, Ov002_ListCardsForFulfillmentOfTheContract },
    { 0x1881, Ov002_ListCardsForReFusion },
    { 0x1889, Ov002_ListCardsForBeastSoulSwap },
    { 0x1895, Ov002_ListCardsForVampireGenesis },
    { 0x189a, Ov002_ListCardsForNamedHandSummon },
    { 0x189e, Ov002_ListCardsForOtherHandGroupMember },
    { 0x189f, Ov002_ListCardsForNamedDeckSearch },
    { 0x18a3, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x18b4, Ov002_ListCardsForSameTypeGraveCards },
    { 0x18c5, Ov002_ListCardsForOtherGraveSkullServants },
    { 0x18cb, Ov002_ListCardsForDoubleAttack },
    { 0x18cc, Ov002_ListCardsForBatteryCharger },
    { 0x18d4, Ov002_ListCardsForHeroSignal },
    { 0x18d9, Ov002_ListCardsForLevelConversionLab },
    { 0x18da, Ov002_ListCardsForRockBombardment },
    { 0x18e0, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x18f4, Ov002_ListCardsForTypeSummonUpTo1500Atk },
    { 0x18f7, Ov002_ListCardsForWroughtweiler },
    { 0x18f8, Ov002_ListAllCardsInGrave },
    { 0x18fe, Ov002_ListCardsForPowerBond },
    { 0x1900, Ov002_ListCardsForLevelFourDeckSummon },
    { 0x1907, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1908, Ov002_ListCardsForBubbleShuffle },
    { 0x190a, Ov002_ListCardsForOwnGraveRevival },
    { 0x1918, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1919, Ov002_ListCardsForNamedDeckSearch },
    { 0x191e, Ov002_ListCardsForVisibleRemovedSummons },
    { 0x191f, Ov002_ListCardsForFusionRecovery },
    { 0x1920, Ov002_ListCardsForHeroFusionAndMaterials },
    { 0x1921, Ov002_ListCardsForDragonsMirror },
    { 0x1927, Ov002_ListCardsForSpiritualEarthArtKurogane },
    { 0x192b, Ov002_ListCardsForARivalAppears },
    { 0x1935, Ov002_ListCardsForActivatableGraveTraps },
    { 0x1938, Ov002_ListCardsForGraveEquipsForWarriors },
    { 0x1939, Ov002_ListCardsForTypeAndAttribute1500AtkMax },
    { 0x193a, Ov002_ListCardsForDivineSwordPhoenixBlade },
    { 0x1944, Ov002_ListCardsForLevelModulation },
    { 0x194f, Ov002_ListCardsForDeckSummonByExactId },
    { 0x1951, Ov002_ListCardsForWaterDragon },
    { 0x195c, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x196a, Ov002_ListDeckSet1961MonstersUpToLevel4 },
    { 0x196f, Ov002_ListCardsForPotOfAvarice },
    { 0x1971, Ov002_ListCardsForRevivableFusionMaterials },
    { 0x1972, Ov002_ListCardsForCard6514 },
    { 0x1973, Ov002_ListRevivableSet1961Monsters },
    { 0x1974, Ov002_ListGraveSet1961Monsters },
    { 0x1978, Ov002_ListCardsForSameNameDeckSummon },
    { 0x1979, Ov002_ListCardsForRollOut },
    { 0x197c, Ov002_ListCardsForArmedChanger },
    { 0x198d, Ov002_ListCardsForMagicalMallet },
    { 0x198e, Ov002_ListCardsForInfernoRecklessSummon },
    { 0x1990, Ov002_ListCardsForOwnGraveRevival },
    { 0x1996, Ov002_ListCardsForWhiteHornsD },
    { 0x19a7, Ov002_ListCardsForDeckSummonByExactId },
    { 0x19ac, Ov002_ListCardsForMagnetCircleLV2 },
    { 0x19ad, Ov002_ListCardsForAncientGearFactory },
    { 0x19ae, Ov002_ListCardsForAncientGearDrill },
    { 0x19b1, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x19b5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x19b6, Ov002_ListCardsForDamageCondenser },
    { 0x19c0, Ov002_ListCardsForEntireOpponentGrave },
    { 0x19c5, Ov002_ListCardsForSameTypeSearchUpTo1500Atk },
    { 0x19ca, Ov002_ListCardsForSameTypeGraveCards },
    { 0x19d7, Ov002_ListCardsForSymbolOfHeritage },
    { 0x19d8, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x19dc, Ov002_ListCardsForSameNameDeckOrExtra },
    { 0x19dd, Ov002_ListCardsForSameNameDeckOrExtra },
    { 0x19ec, Ov002_ListCardsForKuribohOrWingedKuriboh },
    { 0x19f4, Ov002_ListCardsForOpponentGraveRevival },
    { 0x1a03, Ov002_ListCardsForDestinyHeroCaptainTenacious },
    { 0x1a05, Ov002_ListCardsForDestinyHeroDreadmaster },
    { 0x1a0c, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1a10, Ov002_ListCardsForDeckElementalHeroes },
    { 0x1a12, Ov002_ListCardsForOOversoul },
    { 0x1a13, Ov002_ListCardsForHEROFlash },
    { 0x1a16, Ov002_ListCardsForDTime },
    { 0x1a17, Ov002_ListCardsForDestinySignal },
    { 0x1a1a, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1a24, Ov002_ListType17HandMonsterGoingToGrave },
    { 0x1a25, Ov002_ListType17HandMonsterGoingToGrave },
    { 0x1a26, Ov002_ListCardsForVisibleRemovedSameType },
    { 0x1a2b, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a2c, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a2d, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a2e, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a31, Ov002_ListCardsForCelestialTransformation },
    { 0x1a36, Ov002_ListCardsForMiraculousDescent },
    { 0x1a42, Ov002_ListCardsForNamedGraveGroupSummon },
    { 0x1a5c, Ov002_ListCardsForVehicroidConnectionZone },
    { 0x1a5d, Ov002_ListCardsForWonderGarage },
    { 0x1a61, Ov002_ListCardsForDestinyHeroDasher },
    { 0x1a64, Ov002_ListCardsForDestinyHeroFearMonger },
    { 0x1a6a, Ov002_ListCardsForDSpirit },
    { 0x1a6b, Ov002_ListCardsForDestinyMirage },
    { 0x1a6c, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1a76, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1a7b, Ov002_ListCardsForFakeHero },
    { 0x1a7c, Ov002_ListCardsForCommonSoul },
    { 0x1a7d, Ov002_ListCardsForSpellCalling },
    { 0x1a7e, Ov002_ListCardsForFutureFusion },
    { 0x1a7f, Ov002_ListCardsForOverloadFusion },
    { 0x1a80, Ov002_ListCardsForElementalHeroAirman },
    { 0x1a8d, Ov002_ListCardsForMiracleJurassicEgg },
    { 0x1a8f, Ov002_ListCardsForBabycerasaurus },
    { 0x1a97, Ov002_ListCardsForCard6807 },
    { 0x1a98, Ov002_ListCardsForCard6808 },
    { 0x1a9b, Ov002_ListCardsForFossilExcavation },
    { 0x1aa1, Ov002_ListCardsForDinosaurHandSummon },
    { 0x1aa2, Ov002_ListCardsForSurvivalInstinct },
    { 0x1aa9, Ov002_ListCardsForSeismicShockwave },
    { 0x1aae, Ov002_ListCardsForGraveDragonsUpToLevelThree },
    { 0x1aaf, Ov002_ListCardsForGraveDragonsUpToLevelThree },
    { 0x1ab0, Ov002_ListCardsForGraveDragonsUpToLevelThree },
    { 0x1ab1, Ov002_ListCardsForCyberdarkDragon },
    { 0x1ad6, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1ad7, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1adc, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1add, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1af4, Ov002_ListCardsForRitualForegone },
    { 0x1af5, Ov002_ListCardsForInstantFusion },
    { 0x1af9, Ov002_ListCardsForRevivalFromEitherGrave },
    { 0x1afb, Ov002_ListCardsForLevelDown },
    { 0x1b17, Ov002_ListCardsForAncientGearWorkshop },
    { 0x1b1d, Ov002_ListCardsForBurialFromADifferentDimension },
    { 0x1b1f, Ov002_ListCardsForDeckElementalHeroes },
    { 0x1b22, Ov002_ListCardsForReturnSoul },
    { 0x1b25, Ov002_ListCardsForDeckSummonByExactId },
    { 0x1b26, Ov002_ListCardsForDestinyDraw },
    { 0x1b27, Ov002_ListCardsForOverDestiny },
    { 0x1b44, Ov002_ListCardsForEntireOpponentGrave },
    { 0x1b53, Ov002_ListCardsForNormalHandSummonLevelFiveUp },
    { 0x1b62, Ov002_ListCardsForGraveToDeckTop },
    { 0x1b65, Ov002_ListCardsForNormalGraveRevival },
    { 0xfffe, Ov002_ListCardsForAvailableAreaActions },
    { 0xffff, Ov002_ListCardsForEntireSelectedArea },
};
