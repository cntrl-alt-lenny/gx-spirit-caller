/* gOv002_CardListHandlers: which cards an effect offers in a list.
 * Sorted by card number; Ov002_FindCardListHandlerIndex searches it. */
#include "game/card_ids.h"
#include "game/ov002_card_tables.h"
#include "game/ov002_list.h"

extern CardListFunction Ov002_ListCardsForSangan;
extern CardListFunction Ov002_ListCardsForGraveTraps;
extern CardListFunction Ov002_ListCardsForBigEye;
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
extern CardListFunction Ov002_ListCardsForMagicalHats;
extern CardListFunction Ov002_ListCardsForGraverobber;
extern CardListFunction Ov002_ListCardsForAttributeSummonUpTo1500Atk;
extern CardListFunction Ov002_ListCardsForDeckRitualMonsters;
extern CardListFunction Ov002_ListCardsForDeckSummonByExactId;
extern CardListFunction Ov002_ListCardsForDeckRitualSpells;
extern CardListFunction Ov002_ListCardsForDustTornado;
extern CardListFunction Ov002_ListCardsForOwnGraveRevival;
extern CardListFunction Ov002_ListGraveRevivalCardsExceptCopy;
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
extern CardListFunction Ov002_ListCardsForDarkSage;
extern CardListFunction Ov002_ListCardsForCathedralOfNobles;
extern CardListFunction Ov002_ListCardsForFoolishBurial;
extern CardListFunction Ov002_ListCardsForSameAttributeGraveMonsters;
extern CardListFunction Ov002_ListGraveFusionMaterials;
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
extern CardListFunction Ov002_ListCardsForGraveReturnToDeck;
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
extern CardListFunction Ov002_ListCardsForFairyHandCost;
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
    { TIME_WIZARD, Ov002_ListCardsForNamedHandOrDeckSummon },
    { SANGAN, Ov002_ListCardsForSangan },
    { MASK_OF_DARKNESS, Ov002_ListCardsForGraveTraps },
    { BIG_EYE, Ov002_ListCardsForBigEye },
    { ELEGANT_EGOTIST, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1138, Ov002_ListCardsForGravePolymerization },
    { CYBER_STEIN, Ov002_ListCardsForDirectFusionSummons },
    { THUNDER_DRAGON, Ov002_ListCardsForNamedDeckSearch },
    { MAGICIAN_OF_FAITH, Ov002_ListCardsForGraveSpellRecovery },
    { 0x11a0, Ov002_ListCardsForEntireExtraDeck },
    { WITCH_OF_THE_BLACK_FOREST, Ov002_ListCardsForWitchOfTheBlackForest },
    { MAGICAL_LABYRINTH, Ov002_ListCardsForNamedDeckSummon },
    { BERFOMET, Ov002_ListCardsForNamedDeckSearch },
    { CHIMERA_THE_FLYING_MYTHICAL_BEAST, Ov002_ListCardsForEitherNamedGraveSummon },
    { PINCH_HOPPER, Ov002_ListCardsForSameTypeHandSummon },
    { DRILL_BUG, Ov002_ListCardsForUnmarkedDeckParasite },
    { THE_FLUTE_OF_SUMMONING_DRAGON, Ov002_ListCardsForDragonHandSummon },
    { DARK_MAGIC_CURTAIN, Ov002_ListCardsForNamedDeckSummon },
    { POLYMERIZATION, Ov002_ListCardsForHandOrFieldFusion },
    { MONSTER_REBORN, Ov002_ListCardsForRevivalFromEitherGrave },
    { GRAVEDIGGER_GHOUL, Ov002_ListCardsForOpponentGraveMonsters },
    { ANCIENT_TELESCOPE, Ov002_ListCardsForAncientTelescope },
    { SOUL_RELEASE, Ov002_ListCardsForSoulRelease },
    { 0x1303, Ov002_ListCardsForHandOrFieldFusion },
    { FUSION_SAGE, Ov002_ListCardsForNamedDeckSearch },
    { LAST_WILL, Ov002_ListCardsForLastWill },
    { PAINFUL_CHOICE, Ov002_ListCardsForPainfulChoice },
    { GIANT_RAT, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x1334, Ov002_ListCardsForDeckRitualMonsters },
    { UFO_TURTLE, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { GIANT_GERM, Ov002_ListCardsForDeckSummonByExactId },
    { NIMBLE_MOMONGA, Ov002_ListCardsForDeckSummonByExactId },
    { 0x133b, Ov002_ListGraveRevivalCardsExceptCopy },
    { SHINING_ANGEL, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { MOTHER_GRIZZLY, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { FLYING_KAMAKIRI_1, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { 0x1341, Ov002_ListCardsForDeckRitualSpells },
    { MYSTIC_TOMATO, Ov002_ListCardsForAttributeSummonUpTo1500Atk },
    { BACKUP_SOLDIER, Ov002_ListCardsForBackupSoldier },
    { MAJOR_RIOT, Ov002_ListCardsForHandSummonUpToLevelFour },
    { MAGICAL_HATS, Ov002_ListCardsForMagicalHats },
    { THE_SHALLOW_GRAVE, Ov002_ListCardsForOwnGraveRevival },
    { PREMATURE_BURIAL, Ov002_ListCardsForOwnGraveRevival },
    { 0x136a, Ov002_ListCardsForDeckSummonByExactId },
    { GRAVEROBBER, Ov002_ListCardsForGraverobber },
    { DUST_TORNADO, Ov002_ListCardsForDustTornado },
    { CALL_OF_THE_HAUNTED, Ov002_ListCardsForOwnGraveRevival },
    { BIRDFACE, Ov002_ListCardsForNamedDeckSearch },
    { SERPENTINE_PRINCESS, Ov002_ListCardsForSerpentinePrincess },
    { CHOSEN_ONE, Ov002_ListCardsForChosenOne },
    { RETURN_OF_THE_DOOMED, Ov002_ListCardsForBattleLossesThisTurn },
    { DE_FUSION, Ov002_ListCardsForRevivableFusionMaterials },
    { INSECT_IMITATION, Ov002_ListCardsForInsectImitation },
    { 0x143d, Ov002_ListCardsForOpponentGraveByAttribute },
    { 0x1445, Ov002_ListCardsForEntireDeckAndGrave },
    { 0x1446, Ov002_ListCardsForGraveBeastRevival },
    { 0x1449, Ov002_ListCardsForBattleLossesThisTurn },
    { 0x144c, Ov002_ListCardsForBattleLossesThisTurn },
    { 0x1452, Ov002_ListCardsForFlaggedGraveSpells },
    { THE_FORGIVING_MAIDEN, Ov002_ListCardsForBattleLossesThisTurn },
    { DARK_NECROFEAR, Ov002_ListCardsForSameTypeGraveCards },
    { DESTINY_BOARD, Ov002_ListCardsForExactIdInHandOrDeck },
    { DARK_SAGE, Ov002_ListCardsForDarkSage },
    { CATHEDRAL_OF_NOBLES, Ov002_ListCardsForCathedralOfNobles },
    { FOOLISH_BURIAL, Ov002_ListCardsForFoolishBurial },
    { ANCIENT_LAMP, Ov002_ListCardsForNamedHandSummon },
    { KYCOO_THE_GHOST_DESTROYER, Ov002_ListCardsForOpponentGraveMonsters },
    { SUMMONER_OF_ILLUSIONS, Ov002_ListCardsForDirectFusionSummons },
    { 0x1482, Ov002_ListCardsForOwnGraveMonsters },
    { 0x1483, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1484, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1485, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1486, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x1487, Ov002_ListCardsForSameAttributeGraveMonsters },
    { GILASAURUS, Ov002_ListCardsForOwnGraveRevival },
    { 0x148b, Ov002_ListGraveFusionMaterials },
    { SKULL_LAIR, Ov002_ListCardsForSkullLair },
    { FUSION_GATE, Ov002_ListCardsForHandOrFieldFusion },
    { MIRACLE_DIG, Ov002_ListCardsForMiracleDig },
    { ROPE_OF_LIFE, Ov002_ListCardsForRopeOfLife },
    { DRAMATIC_RESCUE, Ov002_ListCardsForDramaticRescue },
    { 0x14ba, Ov002_ListCardsForDeckSummonByExactId },
    { THE_PUPPET_MAGIC_OF_DARK_RULER, Ov002_ListCardsForThePuppetMagicOfDarkRuler },
    { SOUL_DEMOLITION, Ov002_ListCardsForOpponentGraveMonsters },
    { 0x14c4, Ov002_ListCardsForDeckWarriorsUpToLevelFour },
    { MARAUDING_CAPTAIN, Ov002_ListCardsForHandSummonUpToLevelFour },
    { REINFORCEMENT_OF_THE_ARMY, Ov002_ListCardsForDeckWarriorsUpToLevelFour },
    { THE_WARRIOR_RETURNING_ALIVE, Ov002_ListCardsForTheWarriorReturningAlive },
    { 0x14d7, Ov002_ListCardsForSameTypeHandCost },
    { 0x14dd, Ov002_ListCardsForDeckSummonByExactId },
    { 0x14e7, Ov002_ListCardsForEntireOpponentGrave },
    { SPELL_REPRODUCTION, Ov002_ListCardsForGraveSpellRecovery },
    { DE_SPELL_GERM_WEAPON, Ov002_ListCardsForDeckSpells },
    { 0x14ef, Ov002_ListCardsForEntireOwnGrave },
    { AGIDO, Ov002_ListCardsForAgido },
    { SILENT_FIEND, Ov002_ListCardsForNormalGraveRevival },
    { 0x14fd, Ov002_ListCardsForOwnDeckTop },
    { 0x1507, Ov002_ListCardsForPairedExtraDeckSummon },
    { 0x1508, Ov002_ListCardsForPairedExtraDeckSummon },
    { DISAPPEAR, Ov002_ListCardsForEntireOpponentGrave },
    { LAST_TURN, Ov002_ListCardsForLastTurn },
    { VAMPIRE_LORD, Ov002_ListCardsForDeclaredDeckKind },
    { 0x1529, Ov002_ListCardsForNamedHandOrDeckSummon },
    { PYRAMID_TURTLE, Ov002_ListCardsForPyramidTurtle },
    { DARK_SCORPION_BURGLARS, Ov002_ListCardsForDeckSpells },
    { 0x1534, Ov002_ListCardsForSameTypeGraveRevival },
    { BOOK_OF_LIFE, Ov002_ListCardsForBookOfLife },
    { CALL_OF_THE_MUMMY, Ov002_ListCardsForCallOfTheMummy },
    { TOON_TABLE_OF_CONTENTS, Ov002_ListCardsForToonTableOfContents },
    { 0x156a, Ov002_ListCardsForSameTypeGraveRevival },
    { 0x156d, Ov002_ListCardsForOtherPlantGraveRevival },
    { HIDDEN_SOLDIERS, Ov002_ListCardsForHiddenSoldiers },
    { MONSTER_RELIEF, Ov002_ListCardsForLevelFourHandSummon },
    { MACHINE_DUPLICATION, Ov002_ListCardsForSameNameDeckSummon },
    { 0x1585, Ov002_ListCardsForGravekeepersUpTo1500Atk },
    { 0x158b, Ov002_ListCardsForGravekeeperRevival },
    { A_CAT_OF_ILL_OMEN, Ov002_ListCardsForACatOfIllOmen },
    { 0x1593, Ov002_ListCardsForDeckFieldSpells },
    { DIFFERENT_DIMENSION_CAPSULE, Ov002_ListCardsForDeckExceptMarkedParasite },
    { TERRAFORMING, Ov002_ListCardsForDeckFieldSpells },
    { METAMORPHOSIS, Ov002_ListCardsForMetamorphosis },
    { RITE_OF_SPIRIT, Ov002_ListCardsForGravekeeperRevival },
    { ROPE_OF_SPIRIT, Ov002_ListCardsForRopeOfSpirit },
    { 0x15b6, Ov002_ListCardsForDeckSummonByExactId },
    { 0x15b9, Ov002_ListCardsForDeckZombiesUpTo1200Def },
    { 0x15bc, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x15d0, Ov002_ListCardsForNamedHandSummon },
    { 0x15d4, Ov002_ListCardsForNamedHandSummon },
    { 0x15dd, Ov002_ListCardsForEntireOpponentGrave },
    { 0x15e0, Ov002_ListCardsForNamedHandOrDeckSummon },
    { FRONTLINE_BASE, Ov002_ListCardsForFrontlineBase },
    { AUTONOMOUS_ACTION_UNIT, Ov002_ListCardsForOpponentGraveRevival },
    { TRIBUTE_DOLL, Ov002_ListCardsForTributeDoll },
    { 0x1610, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { SKILLED_DARK_MAGICIAN, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { APPRENTICE_MAGICIAN, Ov002_ListCardsForApprenticeMagician },
    { 0x1616, Ov002_ListCardsForGraveSpellsForOpponentPick },
    { MAGICAL_SCIENTIST, Ov002_ListCardsForMagicalScientist },
    { GATHER_YOUR_MIND, Ov002_ListCardsForNamedDeckSearch },
    { SENRI_EYE, Ov002_ListCardsForOpponentDeckTop },
    { EMBLEM_OF_DRAGON_DESTROYER, Ov002_ListCardsForEmblemOfDragonDestroyer },
    { PIGEONHOLING_BOOKS_OF_SPELL, Ov002_ListCardsForTopThreeDeckCards },
    { HIDDEN_BOOK_OF_SPELL, Ov002_ListCardsForGraveSpellRecovery },
    { MIRACLE_RESTORING, Ov002_ListCardsForEitherNamedGraveSummon },
    { EXCAVATION_OF_MAGE_STONES, Ov002_ListCardsForGraveSpellRecovery },
    { 0x1642, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1647, Ov002_ListGuardiansInDeck },
    { 0x164a, Ov002_ListCardsForGraveEquipsForSlot },
    { DARK_SCORPION_CHICK_THE_YELLOW, Ov002_ListCardsForOpponentDeckTop },
    { 0x165a, Ov002_ListCardsForNamedHandOrDeckSummon },
    { CONTRACT_WITH_EXODIA, Ov002_ListCardsForNamedHandSummon },
    { FAIRY_OF_THE_SPRING, Ov002_ListCardsForFairyOfTheSpring },
    { ARSENAL_ROBBER, Ov002_ListCardsForArsenalRobber },
    { MAGICAL_DIMENSION, Ov002_ListCardsForMagicalDimension },
    { 0x167d, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { SAGES_STONE, Ov002_ListCardsForNamedHandOrDeckSummon },
    { DARK_SCORPION_MEANAE_THE_THORN, Ov002_ListCardsForDarkScorpionMeanaeTheThorn },
    { 0x1689, Ov002_ListCardsForDeckEquipSpells },
    { PANDEMONIUM, Ov002_ListCardsForPandemonium },
    { ARCHFIEND_S_ROAR, Ov002_ListCardsForArchfiendsRoar },
    { RAY_OF_HOPE, Ov002_ListCardsForRayOfHope },
    { STRIKE_NINJA, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16bc, Ov002_ListCardsForGraveEquipsForSlot },
    { 0x16c0, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c1, Ov002_ListCardsForNormalHandMonsters },
    { 0x16c2, Ov002_ListCardsForMonstersInBothGraves },
    { 0x16c4, Ov002_ListCardsForOwnGraveSpells },
    { INFERNO, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c6, Ov002_ListCardsForSameAttributeGraveMonsters },
    { GIGANTES, Ov002_ListCardsForSameAttributeGraveMonsters },
    { 0x16c8, Ov002_ListCardsForSameAttributeGraveMonsters },
    { CHAOS_SORCERER, Ov002_ListCardsForLightOrDarkGraveCost },
    { BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, Ov002_ListCardsForLightOrDarkGraveCost },
    { RECYCLE, Ov002_ListCardsForRecycle },
    { PRIMAL_SEED, Ov002_ListCardsForPrimalSeed },
    { DIMENSION_DISTORTION, Ov002_ListCardsForVisibleRemovedSummons },
    { CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END, Ov002_ListCardsForLightOrDarkGraveCost },
    { 0x16f6, Ov002_ListCardsForSameTypeHandSummon },
    { DARK_MAGICIAN_OF_CHAOS, Ov002_ListCardsForGraveSpellRecovery },
    { 0x16fd, Ov002_ListCardsForNamedHandSummon },
    { MANJU_OF_THE_TEN_THOUSAND_HANDS, Ov002_ListCardsForManjuOfTheTenThousandHands },
    { DIMENSION_FUSION, Ov002_ListCardsForVisibleRemovedSummons },
    { DEDICATION_THROUGH_LIGHT_AND_DARKNESS, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { SALVAGE, Ov002_ListCardsForSalvage },
    { ULTRA_EVOLUTION_PILL, Ov002_ListCardsForDinosaurHandSummon },
    { JADE_INSECT_WHISTLE, Ov002_ListCardsForJadeInsectWhistle },
    { ABYSS_SOLDIER, Ov002_ListCardsForSameAttributeHandCost },
    { 0x1741, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1745, Ov002_ListCardsForGraveEquipsForSlot },
    { 0x1746, Ov002_ListCardsForDeclaredDeckKind },
    { 0x1748, Ov002_ListCardsForPotOfGreedHandCost },
    { 0x1754, Ov002_ListCardsForSameAttributeHandCost },
    { 0x1758, Ov002_ListCardsForLightMonsterHandCost },
    { MONSTER_GATE, Ov002_ListCardsForMonsterGate },
    { LIGHT_OF_JUDGMENT, Ov002_ListCardsForLightMonsterHandCost },
    { NINJITSU_ART_OF_TRANSFORMATION, Ov002_ListCardsForNinjitsuArtOfTransformation },
    { BECKONING_LIGHT, Ov002_ListCardsForBeckoningLight },
    { SPIRIT_OF_THE_PHARAOH, Ov002_ListCardsForSpiritOfThePharaoh },
    { 0x178a, Ov002_ListCardsForGraveTraps },
    { 0x178c, Ov002_ListCardsForGraveContinuousSpells },
    { 0x1795, Ov002_ListCardsForNormalRevivalUpToLevelThree },
    { 0x1796, Ov002_ListCardsForDeckNormalsUpToLevelThree },
    { NIGHT_ASSAILANT, Ov002_ListCardsForNightAssailant },
    { SOUL_REVERSAL, Ov002_ListCardsForSoulReversal },
    { THE_FIRST_SARCOPHAGUS, Ov002_ListCardsForTheFirstSarcophagus },
    { HUMAN_WAVE_TACTICS, Ov002_ListCardsForHumanWaveTactics },
    { SOUL_RESURRECTION, Ov002_ListCardsForNormalGraveRevival },
    { RETURN_FROM_THE_DIFFERENT_DIMENSION, Ov002_ListCardsForVisibleRemovedSummons },
    { 0x17c3, Ov002_ListCardsForLevelFourHandSummon },
    { 0x17c5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17c9, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d1, Ov002_ListCardsForNamedHandOrDeckSummon },
    { HORUS_THE_BLACK_FLAME_DRAGON_LV4, Ov002_ListCardsForNamedHandOrDeckSummon },
    { HORUS_THE_BLACK_FLAME_DRAGON_LV6, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x17d5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { MYSTIC_SWORDSMAN_LV2, Ov002_ListCardsForNamedHandOrDeckSummon },
    { MYSTIC_SWORDSMAN_LV4, Ov002_ListCardsForNamedHandOrDeckSummon },
    { ARMED_DRAGON_LV3, Ov002_ListCardsForNamedHandOrDeckSummon },
    { ARMED_DRAGON_LV5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { RED_EYES_B_CHICK, Ov002_ListCardsForNamedHandSummon },
    { 0x17e5, Ov002_ListCardsForTypeSummonUpTo1500Atk },
    { MASKED_DRAGON, Ov002_ListCardsForTypeSummonUpTo1500Atk },
    { DARK_FACTORY_OF_MASS_PRODUCTION, Ov002_ListCardsForDarkFactoryOfMassProduction },
    { ABYSSAL_DESIGNATOR, Ov002_ListCardsForAbyssalDesignator },
    { LEVEL_UP, Ov002_ListCardsForNamedHandOrDeckSummon },
    { THE_GRAVEYARD_IN_THE_FOURTH_DIMENSION, Ov002_ListCardsForTheGraveyardInTheFourthDimension },
    { TWO_MAN_CELL_BATTLE, Ov002_ListCardsForTwoManCellBattle },
    { BIG_WAVE_SMALL_WAVE, Ov002_ListCardsForBigWaveSmallWave },
    { GREEN_GADGET, Ov002_ListCardsForNamedDeckSearch },
    { RED_GADGET, Ov002_ListCardsForNamedDeckSearch },
    { YELLOW_GADGET, Ov002_ListCardsForNamedDeckSearch },
    { SEALED_GOLD_COFFER, Ov002_ListCardsForDeckExceptMarkedParasite },
    { SILENT_SWORDSMAN_LV3, Ov002_ListCardsForNamedHandOrDeckSummon },
    { SILENT_SWORDSMAN_LV5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { SILENT_MAGICIAN_LV4, Ov002_ListCardsForNamedHandOrDeckSummon },
    { MAGICIANS_CIRCLE, Ov002_ListCardsForMagiciansCircle },
    { 0x1820, Ov002_ListCardsForOwnGraveRevival },
    { 0x1821, Ov002_ListCardsForNamedHandSummon },
    { 0x1822, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x183c, Ov002_ListCardsForOpponentGraveMonsters },
    { MOKEY_MOKEY_KING, Ov002_ListCardsForNamedGraveGroupSummon },
    { MONSTER_REINCARNATION, Ov002_ListCardsForMonsterReincarnation },
    { LIGHTEN_THE_LOAD, Ov002_ListCardsForLightenTheLoad },
    { FRUITS_OF_KOZAKYS_STUDIES, Ov002_ListCardsForTopThreeDeckCards },
    { HAND_OF_NEPHTHYS, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x185e, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1864, Ov002_ListCardsForGraveBeasts },
    { 0x1867, Ov002_ListCardsForDeckSummonByExactId },
    { THE_LIGHT_HEX_SEALED_FUSION, Ov002_ListCardsForSameAttributeTributeFusion },
    { THE_DARK_HEX_SEALED_FUSION, Ov002_ListCardsForSameAttributeTributeFusion },
    { THE_EARTH_HEX_SEALED_FUSION, Ov002_ListCardsForSameAttributeTributeFusion },
    { 0x1876, Ov002_ListCardsForDeckBeastsUpToLevelThree },
    { 0x1879, Ov002_ListCardsForDragonHandSummon },
    { A_FEATHER_OF_THE_PHOENIX, Ov002_ListCardsForGraveReturnToDeck },
    { 0x187e, Ov002_ListCardsForNamedHandOrDeckSummon },
    { CENTRIFUGAL_FIELD, Ov002_ListCardsForCentrifugalField },
    { FULFILLMENT_OF_THE_CONTRACT, Ov002_ListCardsForFulfillmentOfTheContract },
    { RE_FUSION, Ov002_ListCardsForReFusion },
    { BEAST_SOUL_SWAP, Ov002_ListCardsForBeastSoulSwap },
    { VAMPIRE_GENESIS, Ov002_ListCardsForVampireGenesis },
    { KAIBAMAN, Ov002_ListCardsForNamedHandSummon },
    { 0x189e, Ov002_ListCardsForOtherHandGroupMember },
    { 0x189f, Ov002_ListCardsForNamedDeckSearch },
    { 0x18a3, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x18b4, Ov002_ListCardsForSameTypeGraveCards },
    { KING_OF_THE_SKULL_SERVANTS, Ov002_ListCardsForOtherGraveSkullServants },
    { DOUBLE_ATTACK, Ov002_ListCardsForDoubleAttack },
    { BATTERY_CHARGER, Ov002_ListCardsForBatteryCharger },
    { HERO_SIGNAL, Ov002_ListCardsForHeroSignal },
    { LEVEL_CONVERSION_LAB, Ov002_ListCardsForLevelConversionLab },
    { ROCK_BOMBARDMENT, Ov002_ListCardsForRockBombardment },
    { 0x18e0, Ov002_ListCardsForSameAttributeGraveMonsters },
    { UFOROID, Ov002_ListCardsForTypeSummonUpTo1500Atk },
    { WROUGHTWEILER, Ov002_ListCardsForWroughtweiler },
    { 0x18f8, Ov002_ListAllCardsInGrave },
    { POWER_BOND, Ov002_ListCardsForPowerBond },
    { 0x1900, Ov002_ListCardsForLevelFourDeckSummon },
    { TRANSCENDENT_WINGS, Ov002_ListCardsForNamedHandOrDeckSummon },
    { BUBBLE_SHUFFLE, Ov002_ListCardsForBubbleShuffle },
    { 0x190a, Ov002_ListCardsForOwnGraveRevival },
    { DES_FROG, Ov002_ListCardsForNamedHandOrDeckSummon },
    { T_A_D_P_O_L_E, Ov002_ListCardsForNamedDeckSearch },
    { 0x191e, Ov002_ListCardsForVisibleRemovedSummons },
    { FUSION_RECOVERY, Ov002_ListCardsForFusionRecovery },
    { MIRACLE_FUSION, Ov002_ListCardsForHeroFusionAndMaterials },
    { DRAGONS_MIRROR, Ov002_ListCardsForDragonsMirror },
    { SPIRITUAL_EARTH_ART_KUROGANE, Ov002_ListCardsForSpiritualEarthArtKurogane },
    { A_RIVAL_APPEARS, Ov002_ListCardsForARivalAppears },
    { 0x1935, Ov002_ListCardsForActivatableGraveTraps },
    { 0x1938, Ov002_ListCardsForGraveEquipsForWarriors },
    { 0x1939, Ov002_ListCardsForTypeAndAttribute1500AtkMax },
    { DIVINE_SWORD_PHOENIX_BLADE, Ov002_ListCardsForDivineSwordPhoenixBlade },
    { LEVEL_MODULATION, Ov002_ListCardsForLevelModulation },
    { HYDROGEDDON, Ov002_ListCardsForDeckSummonByExactId },
    { WATER_DRAGON, Ov002_ListCardsForWaterDragon },
    { BONDING_H2O, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x196a, Ov002_ListDeckSet1961MonstersUpToLevel4 },
    { POT_OF_AVARICE, Ov002_ListCardsForPotOfAvarice },
    { 0x1971, Ov002_ListCardsForRevivableFusionMaterials },
    { 0x1972, Ov002_ListCardsForCard6514 },
    { 0x1973, Ov002_ListRevivableSet1961Monsters },
    { 0x1974, Ov002_ListGraveSet1961Monsters },
    { THE_LEAGUE_OF_UNIFORM_NOMENCLATURE, Ov002_ListCardsForSameNameDeckSummon },
    { ROLL_OUT, Ov002_ListCardsForRollOut },
    { ARMED_CHANGER, Ov002_ListCardsForArmedChanger },
    { MAGICAL_MALLET, Ov002_ListCardsForMagicalMallet },
    { INFERNO_RECKLESS_SUMMON, Ov002_ListCardsForInfernoRecklessSummon },
    { THE_GRAVE_OF_ENKINDLING, Ov002_ListCardsForOwnGraveRevival },
    { WHITE_HORNS_D, Ov002_ListCardsForWhiteHornsD },
    { 0x19a7, Ov002_ListCardsForDeckSummonByExactId },
    { MAGNET_CIRCLE_LV2, Ov002_ListCardsForMagnetCircleLV2 },
    { ANCIENT_GEAR_FACTORY, Ov002_ListCardsForAncientGearFactory },
    { ANCIENT_GEAR_DRILL, Ov002_ListCardsForAncientGearDrill },
    { PHOTON_GENERATOR_UNIT, Ov002_ListCardsForNamedDeckGraveOrHandSummon },
    { 0x19b5, Ov002_ListCardsForNamedHandOrDeckSummon },
    { DAMAGE_CONDENSER, Ov002_ListCardsForDamageCondenser },
    { 0x19c0, Ov002_ListCardsForEntireOpponentGrave },
    { 0x19c5, Ov002_ListCardsForSameTypeSearchUpTo1500Atk },
    { 0x19ca, Ov002_ListCardsForSameTypeGraveCards },
    { SYMBOL_OF_HERITAGE, Ov002_ListCardsForSymbolOfHeritage },
    { 0x19d8, Ov002_ListCardsForNamedHandOrDeckSummon },
    { NEXT_TO_BE_LOST, Ov002_ListCardsForSameNameDeckOrExtra },
    { GENERATION_SHIFT, Ov002_ListCardsForSameNameDeckOrExtra },
    { THE_FLUTE_OF_SUMMONING_KURIBOH, Ov002_ListCardsForKuribohOrWingedKuriboh },
    { 0x19f4, Ov002_ListCardsForOpponentGraveRevival },
    { DESTINY_HERO_CAPTAIN_TENACIOUS, Ov002_ListCardsForDestinyHeroCaptainTenacious },
    { DESTINY_HERO_DREADMASTER, Ov002_ListCardsForDestinyHeroDreadmaster },
    { CLOCK_TOWER_PRISON, Ov002_ListCardsForNamedHandOrDeckSummon },
    { E_EMERGENCY_CALL, Ov002_ListCardsForDeckElementalHeroes },
    { O_OVERSOUL, Ov002_ListCardsForOOversoul },
    { HERO_FLASH, Ov002_ListCardsForHEROFlash },
    { D_TIME, Ov002_ListCardsForDTime },
    { DESTINY_SIGNAL, Ov002_ListCardsForDestinySignal },
    { MACRO_COSMOS, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1a24, Ov002_ListCardsForFairyHandCost },
    { 0x1a25, Ov002_ListCardsForFairyHandCost },
    { 0x1a26, Ov002_ListCardsForVisibleRemovedSameType },
    { 0x1a2b, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a2c, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a2d, Ov002_ListCardsForSameAttributeHandSummon },
    { 0x1a2e, Ov002_ListCardsForSameAttributeHandSummon },
    { CELESTIAL_TRANSFORMATION, Ov002_ListCardsForCelestialTransformation },
    { MIRACULOUS_DESCENT, Ov002_ListCardsForMiraculousDescent },
    { HYSTERIC_PARTY, Ov002_ListCardsForNamedGraveGroupSummon },
    { VEHICROID_CONNECTION_ZONE, Ov002_ListCardsForVehicroidConnectionZone },
    { WONDER_GARAGE, Ov002_ListCardsForWonderGarage },
    { DESTINY_HERO_DASHER, Ov002_ListCardsForDestinyHeroDasher },
    { DESTINY_HERO_FEAR_MONGER, Ov002_ListCardsForDestinyHeroFearMonger },
    { D_SPIRIT, Ov002_ListCardsForDSpirit },
    { DESTINY_MIRAGE, Ov002_ListCardsForDestinyMirage },
    { CHRYSALIS_DOLPHIN, Ov002_ListCardsForNamedHandOrDeckSummon },
    { CONTACT, Ov002_ListCardsForNamedHandOrDeckSummon },
    { FAKE_HERO, Ov002_ListCardsForFakeHero },
    { COMMON_SOUL, Ov002_ListCardsForCommonSoul },
    { SPELL_CALLING, Ov002_ListCardsForSpellCalling },
    { FUTURE_FUSION, Ov002_ListCardsForFutureFusion },
    { OVERLOAD_FUSION, Ov002_ListCardsForOverloadFusion },
    { ELEMENTAL_HERO_AIRMAN, Ov002_ListCardsForElementalHeroAirman },
    { MIRACLE_JURASSIC_EGG, Ov002_ListCardsForMiracleJurassicEgg },
    { BABYCERASAURUS, Ov002_ListCardsForBabycerasaurus },
    { 0x1a97, Ov002_ListCardsForCard6807 },
    { 0x1a98, Ov002_ListCardsForCard6808 },
    { FOSSIL_EXCAVATION, Ov002_ListCardsForFossilExcavation },
    { HUNTING_INSTINCT, Ov002_ListCardsForDinosaurHandSummon },
    { SURVIVAL_INSTINCT, Ov002_ListCardsForSurvivalInstinct },
    { SEISMIC_SHOCKWAVE, Ov002_ListCardsForSeismicShockwave },
    { CYBERDARK_HORN, Ov002_ListCardsForGraveDragonsUpToLevelThree },
    { CYBERDARK_EDGE, Ov002_ListCardsForGraveDragonsUpToLevelThree },
    { CYBERDARK_KEEL, Ov002_ListCardsForGraveDragonsUpToLevelThree },
    { CYBERDARK_DRAGON, Ov002_ListCardsForCyberdarkDragon },
    { 0x1ad6, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1ad7, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1adc, Ov002_ListCardsForNamedHandOrDeckSummon },
    { 0x1add, Ov002_ListCardsForNamedHandOrDeckSummon },
    { RITUAL_FOREGONE, Ov002_ListCardsForRitualForegone },
    { INSTANT_FUSION, Ov002_ListCardsForInstantFusion },
    { MIRACULOUS_REBIRTH, Ov002_ListCardsForRevivalFromEitherGrave },
    { LEVEL_DOWN, Ov002_ListCardsForLevelDown },
    { ANCIENT_GEAR_WORKSHOP, Ov002_ListCardsForAncientGearWorkshop },
    { BURIAL_FROM_A_DIFFERENT_DIMENSION, Ov002_ListCardsForBurialFromADifferentDimension },
    { 0x1b1f, Ov002_ListCardsForDeckElementalHeroes },
    { RETURN_SOUL, Ov002_ListCardsForReturnSoul },
    { 0x1b25, Ov002_ListCardsForDeckSummonByExactId },
    { DESTINY_DRAW, Ov002_ListCardsForDestinyDraw },
    { OVER_DESTINY, Ov002_ListCardsForOverDestiny },
    { 0x1b44, Ov002_ListCardsForEntireOpponentGrave },
    { 0x1b53, Ov002_ListCardsForNormalHandSummonLevelFiveUp },
    { 0x1b62, Ov002_ListCardsForGraveReturnToDeck },
    { 0x1b65, Ov002_ListCardsForNormalGraveRevival },
    { 0xfffe, Ov002_ListCardsForAvailableAreaActions },
    { 0xffff, Ov002_ListCardsForEntireSelectedArea },
};
