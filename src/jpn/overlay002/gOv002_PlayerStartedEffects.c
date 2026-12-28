/* gOv002_PlayerStartedEffects: the effects that the player starts.
 * Sorted by card number; Ov002_FindEffectRecord searches it. */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_FitsSlotOpposingMonsterTarget;
extern CardFunction Ov002_FitsSlotDestroyOpposingMonsterTarget;
extern CardFunction Ov002_FitsSlotTakeControlTarget;
extern CardFunction Ov002_FitsSlotEquipTarget;
extern CardFunction Ov002_FitsSlotTributeMonster;
extern CardFunction Ov002_FitsSlotFaceUpTargetByCardRule;
extern CardFunction Ov002_FitsSlotDestroyOpposingMonsters;
extern CardFunction Ov002_FitsSlotFaceUpMonsterTarget;
extern CardFunction Ov002_FitsSlotDestroyMonsterTarget;
extern CardFunction Ov002_FitsSlotMonsterTarget;
extern CardFunction Ov002_FitsSlotFaceUpMonsterForMassDestruction;
extern CardFunction Ov002_FitsSlotTributeByStats;
extern CardFunction Ov002_FitsSlotOpposingFaceUpMonsterTarget;
extern CardFunction Ov002_FitsSlotDestroyFaceUpTrap;
extern CardFunction Ov002_FitsSlotDestroyOtherSpellTrap;
extern CardFunction Ov002_FitsSlotOpposingAttackPosition;
extern CardFunction Ov002_FitsSlotDestroyOpposingSpellTrapTarget;
extern CardFunction Ov002_FitsSlotOpposingFaceUpGroupEffect;
extern CardFunction Ov002_FitsSlotWoodlandSprite;
extern CardFunction Ov002_FitsSlotTakeControlFaceUpByRule;
extern CardFunction Ov002_FitsSlotTributeForSpecialSummon;
extern CardFunction Ov002_FitsSlotOwnOtherOrEnemyDestruction;
extern CardFunction Ov002_FitsSlotSendSpecifiedOwnMonster;
extern CardFunction Ov002_FitsSlotSkullLair;
extern CardFunction Ov002_FitsSlotSpecialSummonedMonster;
extern CardFunction Ov002_FitsSlotTakeOpposingLevelThreeOrLess;
extern CardFunction Ov002_FitsSlotDestroyOpposingSetSpellTrap;
extern CardFunction Ov002_FitsSlotXYDragonCannon;
extern CardFunction Ov002_FitsSlotYZTankDragon;
extern CardFunction Ov002_FitsSlotTributeOrFollowUpTarget;
extern CardFunction Ov002_FitsSlotExiledForce;
extern CardFunction Ov002_FitsSlotTributeGravekeeperExcept158C;
extern CardFunction Ov002_FitsSlotSendEquipOrDestroyEnemyMonster;
extern CardFunction Ov002_FitsSlotOtherMonster;
extern CardFunction Ov002_FitsSlotDestroyExceptOwnFieldAndSource;
extern CardFunction Ov002_FitsSlotTributeOrDestroyByTributeId;
extern CardFunction Ov002_FitsSlotOpposingSpellTrap;
extern CardFunction Ov002_FitsSlotTributeNormalNonToken;
extern CardFunction Ov002_FitsSlotArmedDragonLV5;
extern CardFunction Ov002_FitsSlotDestroyOpposingUpToAttack;
extern CardFunction Ov002_FitsSlotOwnFaceUpMonsterByRule;
extern CardFunction Ov002_FitsSlotTributeOtherMonster;
extern CardFunction Ov002_FitsSlotTributeForFusion;
extern CardFunction Ov002_FitsSlotShiftingShadows;
extern CardFunction Ov002_FitsSlotTargetOpposingSetCard;
extern CardFunction Ov002_FitsSlotDestroyOpposingCardTarget;
extern CardFunction Ov002_FitsSlotOpposingCardTarget;
extern CardFunction Ov002_FitsSlotOtherAffectedCard;
extern CardFunction Ov002_FitsSlotDestructibleCardTarget;
extern CardFunction Ov002_FitsSlotSpellCounterTarget;
extern CardFunction Ov002_FitsSlotTargetOpposingAttackMonster;
extern CardFunction Ov002_FitsSlotElementalHeroTempest;
extern CardFunction Ov002_FitsSlotOwnFaceUpTargetByTypeOrId;
extern CardFunction Ov002_FitsSlotDestroyOpposingAttackTarget;
extern CardFunction Ov002_FitsSlotOwnTargetBesideFreeZone;
extern CardFunction Ov002_StartPayLifePoints;
extern CardFunction Ov002_StartDiscardCost;
extern CardFunction Ov002_StartMarkOncePerTurn;
extern CardFunction Ov002_StartTheLittleSwordsmanOfAile;
extern CardFunction Ov002_StartMarkOnceWhileFaceUp;
extern CardFunction Ov002_StartChooseOneTribute;
extern CardFunction Ov002_StartTributeEquipAndMonster;
extern CardFunction Ov002_StartSelectAndTributeMonster;
extern CardFunction Ov002_StartChooseEffectAndPayCost;
extern CardFunction Ov002_StartOfferEffectAndApplyCost;
extern CardFunction Ov002_StartTributeSelf;
extern CardFunction Ov002_StartInjectionFairyLily;
extern CardFunction Ov002_StartSelectAndSendSlot;
extern CardFunction Ov002_StartTypeZeroMagicCrusher;
extern CardFunction Ov002_StartTributeSelfOrClearEffect;
extern CardFunction Ov002_StartChooseTwoTributes;
extern CardFunction Ov002_StartCathedralOfNobles;
extern CardFunction Ov002_StartJowgenTheSpiritualist;
extern CardFunction Ov002_StartRemoveFromFieldOrGrave;
extern CardFunction Ov002_StartSkullLair;
extern CardFunction Ov002_StartMarkSelfSetThisTurn;
extern CardFunction Ov002_StartMarkMonsterOrChooseEffect;
extern CardFunction Ov002_StartWaveMotionCannon;
extern CardFunction Ov002_StartSpendOwnSpellCounters;
extern CardFunction Ov002_StartPitchBlackPowerStone;
extern CardFunction Ov002_StartSendHandCost;
extern CardFunction Ov002_StartPayLifePointsAndMarkUse;
extern CardFunction Ov002_StartMarkUseAndDiscardSpell;
extern CardFunction Ov002_StartStrikeNinja;
extern CardFunction Ov002_StartMarkUseAndRemoveFromGrave;
extern CardFunction Ov002_StartSendFieldSpell;
extern CardFunction Ov002_StartChooseAndSendHandCard;
extern CardFunction Ov002_StartChooseAndDiscardHandCard;
extern CardFunction Ov002_StartSendHandMonsterAndStoreAttack;
extern CardFunction Ov002_StartSendSelf;
extern CardFunction Ov002_StartTributeSelfAndReadCounter;
extern CardFunction Ov002_StartChooseTributesAndMarkUse;
extern CardFunction Ov002_StartHandOfNephthys;
extern CardFunction Ov002_StartChooseSpellCounterAmount;
extern CardFunction Ov002_StartChooseFusionAndTributeMaterials;
extern CardFunction Ov002_StartSelectAndSendThreeNamedCards;
extern CardFunction Ov002_StartMarkUseAndPayDiscardCost;
extern CardFunction Ov002_StartDiscardByCategoryAndMarkUse;
extern CardFunction Ov002_StartRemoveChosenGraveCards;
extern CardFunction Ov002_StartMarkUseAndSpendOneCounter;
extern CardFunction Ov002_StartChooseTwoOrThreeTributes;
extern CardFunction Ov002_StartMausoleumOfTheEmperor;
extern CardFunction Ov002_StartMiracleJurassicEgg;
extern CardFunction Ov002_CanActivateOncePerTurn;
extern CardFunction Ov002_CanActivateWithDiscardCost;
extern CardFunction Ov002_CanActivateSpecialSummonFromList;
extern CardFunction Ov002_CanActivateSummonFromHandList;
extern CardFunction Ov002_CanActivateWithListableCard;
extern CardFunction Ov002_CanActivateWithTributableMonster;
extern CardFunction Ov002_CanActivateTheLittleSwordsmanOfAile;
extern CardFunction Ov002_CanActivateZeroAttackerOnce;
extern CardFunction Ov002_CanActivateWithExtraDeckCards;
extern CardFunction Ov002_CanActivateMagicalLabyrinth;
extern CardFunction Ov002_CanActivateCaptureMonster;
extern CardFunction Ov002_CanActivateGearGolemTheMovingFortress;
extern CardFunction Ov002_CanActivateUltimateOffering;
extern CardFunction Ov002_CanActivateSpellTrapResponse;
extern CardFunction Ov002_CanActivateValkyrionTheMagnaWarrior;
extern CardFunction Ov002_CanActivateInjectionFairyLily;
extern CardFunction Ov002_CanActivateRedirectAttackOnOwnMonster;
extern CardFunction Ov002_CanActivateDiscardSpellOrPlay;
extern CardFunction Ov002_CanActivateWithEitherRequiredAlly;
extern CardFunction Ov002_CanActivateSelfTributeOrMarkedRecovery;
extern CardFunction Ov002_CanActivateWithTwoTributableMonsters;
extern CardFunction Ov002_CanActivateCathedralOfNobles;
extern CardFunction Ov002_CanActivateJowgenTheSpiritualist;
extern CardFunction Ov002_CanActivateRemoveFromGraveOrField;
extern CardFunction Ov002_CanActivateRemoveMonstersByLevel;
extern CardFunction Ov002_CanActivateSoulDemolition;
extern CardFunction Ov002_CanActivateTributeSelf;
extern CardFunction Ov002_CanActivateOwnBattleWithHandCost;
extern CardFunction Ov002_CanActivateMainPhaseOneDiscardOnce;
extern CardFunction Ov002_CanActivateTheDragonsBead;
extern CardFunction Ov002_CanActivateSummonFromListIfFlagClear;
extern CardFunction Ov002_CanActivateRoyalOppression;
extern CardFunction Ov002_CanActivateSelfTributeWithTwoCounters;
extern CardFunction Ov002_CanActivateSetSelfFaceDown;
extern CardFunction Ov002_CanActivateCallOfTheMummy;
extern CardFunction Ov002_CanActivateExarionUniverse;
extern CardFunction Ov002_CanActivateToonDefense;
extern CardFunction Ov002_CanActivateCardShuffle;
extern CardFunction Ov002_CanActivateUnionEquipOrSummon;
extern CardFunction Ov002_CanActivateRemoveTwoForSummon;
extern CardFunction Ov002_CanActivateUnionOrMainPhaseOneOption;
extern CardFunction Ov002_CanActivateUnionOrUnmarkedEquip;
extern CardFunction Ov002_CanActivateEquipWithoutExistingUnion;
extern CardFunction Ov002_CanActivateTributeSelfToSpecialSummon;
extern CardFunction Ov002_CanActivateFrontlineBase;
extern CardFunction Ov002_CanActivateWaveMotionCannon;
extern CardFunction Ov002_CanActivateSpendCountersAndTribute;
extern CardFunction Ov002_CanActivateSpendOwnSpellCounters;
extern CardFunction Ov002_CanActivateRoyalMagicalLibrary;
extern CardFunction Ov002_CanActivateTribeInfectingVirus;
extern CardFunction Ov002_CanActivatePitchBlackPowerStone;
extern CardFunction Ov002_CanActivateWithHandSendCost;
extern CardFunction Ov002_CanActivateDiscardSpellOnce;
extern CardFunction Ov002_CanActivateStrikeNinja;
extern CardFunction Ov002_CanActivateRemoveTwoFromGraveOnce;
extern CardFunction Ov002_CanActivateRemoveFromGraveOnce;
extern CardFunction Ov002_CanActivateOnceIfNotAttacked;
extern CardFunction Ov002_CanActivateSendFaceUpUmi;
extern CardFunction Ov002_CanActivateAbyssSoldier;
extern CardFunction Ov002_CanActivateTributeWhileAheadOnLife;
extern CardFunction Ov002_CanActivateSummonWithZoneAndDeckOrList;
extern CardFunction Ov002_CanActivateDrawWithHandCost;
extern CardFunction Ov002_CanActivateWithListableOtherHandCard;
extern CardFunction Ov002_CanActivateWithThreeCopiesAndTwoFits;
extern CardFunction Ov002_CanActivateBlueEyesShiningDragon;
extern CardFunction Ov002_CanActivateSendMonsterForAttackLimit;
extern CardFunction Ov002_CanActivateRedEyesBChick;
extern CardFunction Ov002_CanActivateTributeForCounterBasedSummon;
extern CardFunction Ov002_CanActivateListSummonOnceWithHand;
extern CardFunction Ov002_CanActivateLightenTheLoad;
extern CardFunction Ov002_CanActivateAstralBarrier;
extern CardFunction Ov002_CanActivateOnceInAttackPosition;
extern CardFunction Ov002_CanActivateHandOfNephthys;
extern CardFunction Ov002_CanActivateWithSpellCounters;
extern CardFunction Ov002_CanActivateTributeForFusion;
extern CardFunction Ov002_CanActivateSendSelfForTwoZones;
extern CardFunction Ov002_CanActivateSummonFromHandOnce;
extern CardFunction Ov002_CanActivateVampireGenesis;
extern CardFunction Ov002_CanActivateTributeSelfForHandSummon;
extern CardFunction Ov002_CanActivateSendThreeKindsForSummon;
extern CardFunction Ov002_CanActivateSendSelfForThreeInGrave;
extern CardFunction Ov002_CanActivateDiscardSpellWithFreeZone;
extern CardFunction Ov002_CanActivateDiscardOncePerTurn;
extern CardFunction Ov002_CanActivateShiftingShadows;
extern CardFunction Ov002_CanActivateSendUmiWithHandOption;
extern CardFunction Ov002_CanActivateRemoveByStoredCount;
extern CardFunction Ov002_CanActivateSummonWithDeckAndSpellCost;
extern CardFunction Ov002_CanActivateWingedKuribohLV10;
extern CardFunction Ov002_CanActivateListSummonWithSpellDiscard;
extern CardFunction Ov002_CanActivateReplyToTargetWithHandCost;
extern CardFunction Ov002_CanActivateOnceWithSlotCounter;
extern CardFunction Ov002_CanActivateTributeEquippedForSummon;
extern CardFunction Ov002_CanActivateOnceInAttackWithFlag19Clear;
extern CardFunction Ov002_CanActivateOnceWithDeck;
extern CardFunction Ov002_CanActivateWithThreeHarpiesOnce;
extern CardFunction Ov002_CanActivateMausoleumOfTheEmperor;
extern CardFunction Ov002_CanActivateChrysalisDolphin;
extern CardFunction Ov002_CanActivateWhileUnequipped;
extern CardFunction Ov002_CanActivateDiscardOnceWithEnemyHand;
extern CardFunction Ov002_CanActivateMiracleJurassicEgg;
extern CardFunction Ov002_CanActivateSuperConductorTyranno;
extern CardFunction Ov002_CanActivateCaptureWithSlotMark;
extern CardFunction Ov002_CanActivateMoveToAdjacentZoneOnce;
extern CardFunction Ov002_ResolveDestroyTarget;
extern CardFunction Ov002_ResolveDestroyFittingSlots;
extern CardFunction Ov002_ResolveLifePointChanges;
extern CardFunction Ov002_ResolveNegateAndDestroyEffect;
extern CardFunction Ov002_ResolveDrawCards;
extern CardFunction Ov002_ResolveSpecialSummonFromHand;
extern CardFunction Ov002_ResolveTimeWizard;
extern CardFunction Ov002_ResolveApplyEffectToSelf;
extern CardFunction Ov002_ResolveSummonNamedListChoice;
extern CardFunction Ov002_ResolveZeroAttackerAttack;
extern CardFunction Ov002_ResolveRecoverPolymerization;
extern CardFunction Ov002_ResolveSummonFusionChoice;
extern CardFunction Ov002_ResolveGoddessOfWhim;
extern CardFunction Ov002_ResolveExtraDeckChoiceToGraveOrRemove;
extern CardFunction Ov002_ResolveReturnTargetToHand;
extern CardFunction Ov002_ResolveRevealTargetBriefly;
extern CardFunction Ov002_ResolveLinkTargetToActiveMonster;
extern CardFunction Ov002_ResolveEquipTargetToSelf;
extern CardFunction Ov002_ResolveDestroyOnTwoOfThreeHeads;
extern CardFunction Ov002_ResolveReviveGraveTarget;
extern CardFunction Ov002_ResolveRemoveGraveTargets;
extern CardFunction Ov002_ResolveApplyKindTwoToTarget;
extern CardFunction Ov002_ResolveUltimateOffering;
extern CardFunction Ov002_ResolveChangeTargetControl;
extern CardFunction Ov002_ResolveReturnFittingSlotsToHand;
extern CardFunction Ov002_ResolveSummonDeckChoiceByPosition;
extern CardFunction Ov002_ResolveApplyPlayerZeroEffect;
extern CardFunction Ov002_ResolveReviveCompleteMaterialGroup;
extern CardFunction Ov002_ResolveApplySelfBattleEffect;
extern CardFunction Ov002_ResolveSummonTokens;
extern CardFunction Ov002_ResolveRedirectAttackToFittingTarget;
extern CardFunction Ov002_ResolveSummonFilteredDeckChoice;
extern CardFunction Ov002_ResolveTypeZeroMagicCrusher;
extern CardFunction Ov002_ResolveDestroyAgainByGraveIncrease;
extern CardFunction Ov002_ResolveChooseGraveRecoveryOrReturn;
extern CardFunction Ov002_ResolveCathedralOfNobles;
extern CardFunction Ov002_ResolveApplySelfSlotEffect;
extern CardFunction Ov002_ResolveSummonFusionWithEffectId;
extern CardFunction Ov002_ResolveApplySelfEffectPer300;
extern CardFunction Ov002_ResolveChangeFittingTargetPosition;
extern CardFunction Ov002_ResolveSkullLair;
extern CardFunction Ov002_ResolveApplyPlayerEffect;
extern CardFunction Ov002_ResolveNegateAndMarkSpellOrTrap;
extern CardFunction Ov002_ResolveApplyKindFiveToFittingSlots;
extern CardFunction Ov002_ResolveNegateFromActiveSource;
extern CardFunction Ov002_ResolveTheDragonsBead;
extern CardFunction Ov002_ResolveReturnSelfAndSummonFirstChoice;
extern CardFunction Ov002_ResolveRoyalOppression;
extern CardFunction Ov002_ResolveSetSelfAndShuffleMonsters;
extern CardFunction Ov002_ResolveSetSelfFaceDownDefence;
extern CardFunction Ov002_ResolveCallOfTheMummy;
extern CardFunction Ov002_ResolveSummonSingleToken;
extern CardFunction Ov002_ResolveLinkSelfToBattleSlot;
extern CardFunction Ov002_ResolveApplyKindThreeToTarget;
extern CardFunction Ov002_ResolveCardShuffle;
extern CardFunction Ov002_ResolveUnionEquipOrSummon;
extern CardFunction Ov002_ResolveUnionOrMarkRecordedCopy;
extern CardFunction Ov002_ResolveUnionOrTurnEquippedMonster;
extern CardFunction Ov002_ResolveRouletteBarrel;
extern CardFunction Ov002_ResolveMarkPlayerAndSummonFromList;
extern CardFunction Ov002_ResolvePitchBlackPowerStone;
extern CardFunction Ov002_ResolveDestroyByDieRoll;
extern CardFunction Ov002_ResolveArchfiendsOath;
extern CardFunction Ov002_ResolveStrikeNinja;
extern CardFunction Ov002_ResolveRemoveGraveChoicesForSelfEffect;
extern CardFunction Ov002_ResolveRemoveTargetFromPlay;
extern CardFunction Ov002_ResolveSummonRemovedTarget;
extern CardFunction Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd;
extern CardFunction Ov002_ResolveMarkPlayerAndCheckSanctuary;
extern CardFunction Ov002_ResolveDestroyWithSanctuary;
extern CardFunction Ov002_ResolveDestroyOnThreeMatchingCoins;
extern CardFunction Ov002_ResolveRemoveFittingSlotsOrBurySelf;
extern CardFunction Ov002_ResolveNegateAndDestroyIfActive;
extern CardFunction Ov002_ResolveSendHandCardThenRevive;
extern CardFunction Ov002_ResolveSelectNewAttribute;
extern CardFunction Ov002_ResolveLightenTheLoad;
extern CardFunction Ov002_ResolveCoinCallDamage;
extern CardFunction Ov002_ResolveSummonStoredFusion;
extern CardFunction Ov002_ResolveSummonTwoDeckChoices;
extern CardFunction Ov002_ResolveTossThenSelectDestruction;
extern CardFunction Ov002_ResolveShiftingShadows;
extern CardFunction Ov002_ResolveSendFittingSlotsAndHandToGrave;
extern CardFunction Ov002_ResolveClearCountersAfterDestruction;
extern CardFunction Ov002_ResolveWingedKuribohLV10;
extern CardFunction Ov002_ResolveSparkBlaster;
extern CardFunction Ov002_ResolveSwitchTargetByPosition;
extern CardFunction Ov002_ResolveMarkOn500Damage;
extern CardFunction Ov002_ResolveRemoveTargetKeepingEffects;
extern CardFunction Ov002_ResolveDestinyHeroDiamondDude;
extern CardFunction Ov002_ResolveDestroyTargetIfActive;
extern CardFunction Ov002_ResolveMausoleumOfTheEmperor;
extern CardFunction Ov002_ResolveChrysalisDolphin;
extern CardFunction Ov002_ResolveElementalHeroAquaNeos;
extern CardFunction Ov002_ResolveNeoSpacianAquaDolphin;
extern CardFunction Ov002_ResolveCopyTargetCardId;
extern CardFunction Ov002_ResolveAddTargetCounterByEffect;
extern CardFunction Ov002_ResolveDestroyOnDieTwoThroughFive;
extern CardFunction Ov002_ResolveMoveSelfToAdjacentZone;
extern CardFunction Ov002_ResolveMoveTargetToAdjacentZone;
extern CardFunction Ov002_CanActivateFusionFromList;
extern CardFunction Ov002_ResolveFusionSummon;
extern CardFunction Ov002_ChooseFieldTarget;
extern CardFunction Ov002_ChooseListTarget;
extern CardFunction Ov002_ChooseAttackingSlot;
extern CardFunction Ov002_ChooseDistinctFieldTargets;
extern CardFunction Ov002_ChooseMonsterType;
extern CardFunction Ov002_ChooseDeclaredCardName;
extern CardFunction Ov002_ChooseThreeNamedGraveCopies;
extern CardFunction Ov002_ChooseSoulDemolition;
extern CardFunction Ov002_ChooseUnionEquipTarget;
extern CardFunction Ov002_ChoosePitchBlackPowerStone;
extern CardFunction Ov002_ChooseAdjacentFreeMonsterZone;
extern CardFunction Ov002_ChooseTargetThenAdjacentZone;

const CardEffect gOv002_PlayerStartedEffects[224] = {
    { 0x0fb6, Ov002_ResolveTimeWizard, Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x0fff, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeMonster, 0, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x10ac, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateTheLittleSwordsmanOfAile, Ov002_StartTheLittleSwordsmanOfAile, 0 },
    { 0x1119, Ov002_ResolveZeroAttackerAttack, 0, Ov002_CanActivateZeroAttackerOnce, Ov002_StartMarkOnceWhileFaceUp, Ov002_ChooseAttackingSlot },
    { 0x111a, Ov002_ResolveZeroAttackerAttack, 0, Ov002_CanActivateZeroAttackerOnce, Ov002_StartMarkOnceWhileFaceUp, Ov002_ChooseAttackingSlot },
    { 0x111b, Ov002_ResolveZeroAttackerAttack, 0, Ov002_CanActivateZeroAttackerOnce, Ov002_StartMarkOnceWhileFaceUp, Ov002_ChooseAttackingSlot },
    { 0x1138, Ov002_ResolveRecoverPolymerization, 0, Ov002_CanActivateWithListableCard, Ov002_StartPayLifePoints, 0 },
    { 0x114a, Ov002_ResolveSummonFusionChoice, 0, Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, 0 },
    { 0x1153, Ov002_ResolveGoddessOfWhim, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x11a0, Ov002_ResolveExtraDeckChoiceToGraveOrRemove, 0, Ov002_CanActivateWithExtraDeckCards, Ov002_StartPayLifePoints, 0 },
    { 0x11a6, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTributableMonster, Ov002_StartChooseOneTribute, 0 },
    { 0x1232, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateMagicalLabyrinth, Ov002_StartTributeEquipAndMonster, 0 },
    { 0x1281, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlTarget, Ov002_CanActivateCaptureMonster, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1284, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlTarget, Ov002_CanActivateCaptureMonster, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x128d, Ov002_ResolveDestroyOnTwoOfThreeHeads, Ov002_FitsSlotDestroyOpposingMonsterTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x128e, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTrap, Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters, Ov002_ChooseFieldTarget },
    { 0x1295, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateGearGolemTheMovingFortress, Ov002_StartPayLifePointsAndMarkUse, 0 },
    { 0x12f3, Ov002_ResolveUltimateOffering, 0, Ov002_CanActivateUltimateOffering, Ov002_StartOfferEffectAndApplyCost, 0 },
    { 0x1337, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1386, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateWithTwoTributableMonsters, Ov002_StartChooseTwoTributes, 0 },
    { 0x138a, Ov002_ResolveReviveCompleteMaterialGroup, 0, Ov002_CanActivateValkyrionTheMagnaWarrior, Ov002_StartTributeSelf, Ov002_ChooseThreeNamedGraveCopies },
    { 0x13a7, Ov002_ResolveApplySelfBattleEffect, 0, Ov002_CanActivateInjectionFairyLily, Ov002_StartInjectionFairyLily, 0 },
    { 0x13a8, Ov002_ResolveLifePointChanges, Ov002_FitsSlotWoodlandSprite, 0, Ov002_StartSelectAndSendSlot, 0 },
    { 0x1402, Ov002_ResolveRedirectAttackToFittingTarget, Ov002_FitsSlotOwnFaceUpTargetByTypeOrId, Ov002_CanActivateRedirectAttackOnOwnMonster, 0, Ov002_ChooseFieldTarget },
    { 0x1421, Ov002_ResolveTypeZeroMagicCrusher, 0, Ov002_CanActivateDiscardSpellOrPlay, Ov002_StartTypeZeroMagicCrusher, 0 },
    { 0x1436, Ov002_ResolveDestroyAgainByGraveIncrease, Ov002_FitsSlotOwnOtherOrEnemyDestruction, Ov002_CanActivateWithEitherRequiredAlly, 0, 0 },
    { 0x143b, Ov002_ResolveRedirectAttackToFittingTarget, Ov002_FitsSlotOwnFaceUpTargetByTypeOrId, Ov002_CanActivateRedirectAttackOnOwnMonster, 0, Ov002_ChooseFieldTarget },
    { 0x1449, Ov002_ResolveChooseGraveRecoveryOrReturn, 0, Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x144b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTwoTributableMonsters, Ov002_StartChooseTwoTributes, 0 },
    { 0x144c, Ov002_ResolveChooseGraveRecoveryOrReturn, 0, Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x1452, Ov002_ResolveChooseGraveRecoveryOrReturn, 0, Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x1455, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTwoTributableMonsters, Ov002_StartChooseTwoTributes, 0 },
    { 0x1457, Ov002_ResolveChooseGraveRecoveryOrReturn, 0, Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x146f, Ov002_ResolveCathedralOfNobles, Ov002_FitsSlotSendSpecifiedOwnMonster, Ov002_CanActivateCathedralOfNobles, Ov002_StartCathedralOfNobles, 0 },
    { 0x1476, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateSummonFromHandList, 0, 0 },
    { 0x147f, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotSpecialSummonedMonster, Ov002_CanActivateJowgenTheSpiritualist, Ov002_StartJowgenTheSpiritualist, 0 },
    { 0x1482, Ov002_ResolveApplySelfEffectPer300, 0, Ov002_CanActivateRemoveFromGraveOrField, Ov002_StartRemoveFromFieldOrGrave, 0 },
    { 0x148c, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, Ov002_StartTributeSelf, 0 },
    { 0x1490, Ov002_ResolveSkullLair, Ov002_FitsSlotSkullLair, Ov002_CanActivateRemoveMonstersByLevel, Ov002_StartSkullLair, 0 },
    { 0x149c, Ov002_ResolveFusionSummon, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { 0x14b6, Ov002_ResolveNegateAndMarkSpellOrTrap, 0, Ov002_CanActivateSpellTrapResponse, Ov002_StartPayLifePoints, 0 },
    { 0x14b8, Ov002_ResolveApplyKindFiveToFittingSlots, Ov002_FitsSlotTakeOpposingLevelThreeOrLess, Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, 0 },
    { 0x14b9, Ov002_ResolveApplyKindThreeToTarget, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, Ov002_ChooseFieldTarget },
    { 0x14c2, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateSoulDemolition, Ov002_StartOfferEffectAndApplyCost, Ov002_ChooseSoulDemolition },
    { 0x14c5, Ov002_ResolveDestroyTarget, Ov002_FitsSlotTributeOrFollowUpTarget, 0, Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { 0x14c7, Ov002_ResolveNegateFromActiveSource, 0, Ov002_CanActivateSpellTrapResponse, Ov002_StartPayLifePoints, 0 },
    { 0x14cb, Ov002_ResolveDestroyTarget, Ov002_FitsSlotExiledForce, Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, Ov002_ChooseFieldTarget },
    { 0x14d7, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateOwnBattleWithHandCost, Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x14dc, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateMainPhaseOneDiscardOnce, Ov002_StartMarkUseAndPayDiscardCost, 0 },
    { 0x14de, Ov002_ResolveTheDragonsBead, 0, Ov002_CanActivateTheDragonsBead, Ov002_StartOfferEffectAndApplyCost, 0 },
    { 0x1507, Ov002_ResolveReturnSelfAndSummonFirstChoice, 0, Ov002_CanActivateSummonFromListIfFlagClear, 0, 0 },
    { 0x1508, Ov002_ResolveReturnSelfAndSummonFirstChoice, 0, Ov002_CanActivateSummonFromListIfFlagClear, 0, 0 },
    { 0x1517, Ov002_ResolveRoyalOppression, 0, Ov002_CanActivateRoyalOppression, Ov002_StartOfferEffectAndApplyCost, 0 },
    { 0x1527, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1528, Ov002_ResolveSetSelfAndShuffleMonsters, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1529, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSelfTributeWithTwoCounters, Ov002_StartTributeSelf, 0 },
    { 0x152a, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x152b, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x152c, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x152d, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x152e, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1533, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1534, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1535, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x153b, Ov002_ResolveCallOfTheMummy, 0, Ov002_CanActivateCallOfTheMummy, Ov002_StartMarkOncePerTurn, 0 },
    { 0x154c, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateExarionUniverse, 0, 0 },
    { 0x1561, Ov002_ResolveLinkSelfToBattleSlot, 0, Ov002_CanActivateToonDefense, 0, 0 },
    { 0x1565, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTributableMonster, Ov002_StartChooseOneTribute, 0 },
    { 0x158c, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeGravekeeperExcept158C, 0, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1599, Ov002_ResolveCardShuffle, 0, Ov002_CanActivateCardShuffle, Ov002_StartChooseEffectAndPayCost, 0 },
    { 0x15b0, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15b1, Ov002_ResolveDestroyTarget, Ov002_FitsSlotXYDragonCannon, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x15b3, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15b4, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingCardTarget, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x15bc, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateRemoveTwoForSummon, Ov002_StartRemoveChosenGraveCards, 0 },
    { 0x15ce, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15cf, Ov002_ResolveUnionOrMarkRecordedCopy, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionOrMainPhaseOneOption, Ov002_StartMarkMonsterOrChooseEffect, Ov002_ChooseUnionEquipTarget },
    { 0x15d1, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15d3, Ov002_ResolveUnionOrTurnEquippedMonster, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionOrUnmarkedEquip, Ov002_StartMarkMonsterOrChooseEffect, Ov002_ChooseUnionEquipTarget },
    { 0x15d5, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15d6, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15d7, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x15d8, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateEquipWithoutExistingUnion, 0, Ov002_ChooseFieldTarget },
    { 0x15df, Ov002_ResolveRouletteBarrel, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x15e0, Ov002_ResolveMarkPlayerAndSummonFromList, 0, Ov002_CanActivateTributeSelfToSpecialSummon, Ov002_StartTributeSelf, 0 },
    { 0x15e2, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateFrontlineBase, Ov002_StartMarkOncePerTurn, 0 },
    { 0x15ee, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWaveMotionCannon, Ov002_StartWaveMotionCannon, 0 },
    { 0x15f9, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSetSpellTrap, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x15fa, Ov002_ResolveDestroyTarget, Ov002_FitsSlotYZTankDragon, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x15fc, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, Ov002_StartDiscardCost, 0 },
    { 0x1610, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSpendCountersAndTribute, Ov002_StartTributeSelf, 0 },
    { 0x1611, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSpendCountersAndTribute, Ov002_StartTributeSelf, 0 },
    { 0x1615, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget, Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters, Ov002_ChooseFieldTarget },
    { 0x1617, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap, Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters, Ov002_ChooseFieldTarget },
    { 0x1619, Ov002_ResolveSummonFusionWithEffectId, 0, Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, 0 },
    { 0x161a, Ov002_ResolveDrawCards, 0, Ov002_CanActivateRoyalMagicalLibrary, Ov002_StartSpendOwnSpellCounters, 0 },
    { 0x161c, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, Ov002_CanActivateTribeInfectingVirus, Ov002_StartDiscardCost, Ov002_ChooseMonsterType },
    { 0x1620, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x1624, Ov002_ResolvePitchBlackPowerStone, Ov002_FitsSlotSpellCounterTarget, Ov002_CanActivatePitchBlackPowerStone, Ov002_StartPitchBlackPowerStone, Ov002_ChoosePitchBlackPowerStone },
    { 0x1627, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTributableMonster, Ov002_StartChooseOneTribute, 0 },
    { 0x164b, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSendEquipOrDestroyEnemyMonster, 0, Ov002_StartSelectAndSendSlot, Ov002_ChooseFieldTarget },
    { 0x1684, Ov002_ResolveApplyPlayerZeroEffect, 0, Ov002_CanActivateOncePerTurn, Ov002_StartPayLifePointsAndMarkUse, 0 },
    { 0x1693, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x1695, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherMonster, Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters, 0 },
    { 0x1696, Ov002_ResolveDestroyByDieRoll, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x169d, Ov002_ResolveArchfiendsOath, 0, Ov002_CanActivateOnceWithDeck, Ov002_StartPayLifePointsAndMarkUse, Ov002_ChooseDeclaredCardName },
    { 0x16b2, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget, Ov002_CanActivateDiscardSpellOnce, Ov002_StartMarkUseAndDiscardSpell, Ov002_ChooseFieldTarget },
    { 0x16b9, Ov002_ResolveStrikeNinja, 0, Ov002_CanActivateStrikeNinja, Ov002_StartStrikeNinja, 0 },
    { 0x16c0, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateRemoveTwoFromGraveOnce, Ov002_StartMarkUseAndRemoveFromGrave, Ov002_ChooseFieldTarget },
    { 0x16c4, Ov002_ResolveRemoveGraveChoicesForSelfEffect, 0, Ov002_CanActivateRemoveFromGraveOnce, Ov002_StartMarkOncePerTurn, 0 },
    { 0x16c9, Ov002_ResolveRemoveTargetFromPlay, Ov002_FitsSlotFaceUpMonsterTarget, Ov002_CanActivateOnceIfNotAttacked, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x16cb, Ov002_ResolveRemoveTargetFromPlay, Ov002_FitsSlotMonsterTarget, Ov002_CanActivateOnceIfNotAttacked, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x16e4, Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd, 0, 0, Ov002_StartPayLifePoints, 0 },
    { 0x16fa, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1702, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeByStats, 0, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1707, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyExceptOwnFieldAndSource, Ov002_CanActivateSendFaceUpUmi, Ov002_StartSendFieldSpell, 0 },
    { 0x1708, Ov002_ResolveDestroyTarget, Ov002_FitsSlotTributeOrDestroyByTributeId, 0, Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { 0x1727, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotDestructibleCardTarget, Ov002_CanActivateAbyssSoldier, Ov002_StartChooseAndDiscardHandCard, Ov002_ChooseFieldTarget },
    { 0x173f, Ov002_ResolveMarkPlayerAndCheckSanctuary, 0, Ov002_CanActivateTributeWhileAheadOnLife, Ov002_StartTributeSelf, 0 },
    { 0x1741, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSummonWithZoneAndDeckOrList, Ov002_StartPayLifePoints, 0 },
    { 0x1748, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawWithHandCost, Ov002_StartChooseAndSendHandCard, 0 },
    { 0x174c, Ov002_ResolveDestroyOnTwoOfThreeHeads, Ov002_FitsSlotDestroyOpposingCardTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1753, Ov002_ResolveDestroyTarget, Ov002_FitsSlotTributeOrFollowUpTarget, 0, Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { 0x1754, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotOpposingSpellTrap, Ov002_CanActivateWithListableOtherHandCard, Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x1758, Ov002_ResolveDestroyWithSanctuary, Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateWithListableOtherHandCard, Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x178f, Ov002_ResolveDestroyOnThreeMatchingCoins, Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1790, Ov002_ResolveDrawCards, Ov002_FitsSlotTributeByStats, Ov002_CanActivateWithThreeCopiesAndTwoFits, Ov002_StartChooseTwoOrThreeTributes, 0 },
    { 0x179b, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeNormalNonToken, 0, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x17bc, Ov002_ResolveRemoveFittingSlotsOrBurySelf, Ov002_FitsSlotOtherAffectedCard, 0, Ov002_StartPayLifePoints, 0 },
    { 0x17c2, Ov002_ResolveNegateAndMarkSpellOrTrap, 0, Ov002_CanActivateBlueEyesShiningDragon, 0, 0 },
    { 0x17c6, Ov002_ResolveNegateAndDestroyIfActive, 0, Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { 0x17d4, Ov002_ResolveNegateAndDestroyIfActive, 0, Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { 0x17da, Ov002_ResolveDestroyTarget, Ov002_FitsSlotArmedDragonLV5, Ov002_CanActivateSendMonsterForAttackLimit, Ov002_StartSendHandMonsterAndStoreAttack, Ov002_ChooseFieldTarget },
    { 0x17db, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingUpToAttack, Ov002_CanActivateSendMonsterForAttackLimit, Ov002_StartSendHandMonsterAndStoreAttack, 0 },
    { 0x17dd, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateRedEyesBChick, Ov002_StartSendSelf, 0 },
    { 0x17e1, Ov002_ResolveLifePointChanges, Ov002_FitsSlotOwnFaceUpMonsterByRule, 0, Ov002_StartSelectAndSendSlot, 0 },
    { 0x1810, Ov002_ResolveSummonTokens, 0, Ov002_CanActivateTributeForCounterBasedSummon, Ov002_StartTributeSelfAndReadCounter, 0 },
    { 0x1820, Ov002_ResolveSendHandCardThenRevive, 0, Ov002_CanActivateListSummonOnceWithHand, Ov002_StartMarkOncePerTurn, Ov002_ChooseListTarget },
    { 0x1821, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateTributeSelfForHandSummon, Ov002_StartTributeSelf, 0 },
    { 0x1825, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x1835, Ov002_ResolveApplySelfSlotEffect, Ov002_FitsSlotTributeByStats, Ov002_CanActivateOncePerTurn, Ov002_StartChooseTributesAndMarkUse, 0 },
    { 0x183a, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, Ov002_StartTributeSelf, 0 },
    { 0x183b, Ov002_ResolveSelectNewAttribute, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1847, Ov002_ResolveLightenTheLoad, 0, Ov002_CanActivateLightenTheLoad, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1852, Ov002_ResolveLinkSelfToBattleSlot, 0, Ov002_CanActivateAstralBarrier, 0, 0 },
    { 0x1855, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeByStats, Ov002_CanActivateOnceInAttackPosition, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x185d, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotTributeOtherMonster, Ov002_CanActivateHandOfNephthys, Ov002_StartHandOfNephthys, 0 },
    { 0x1863, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x186a, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateWithSpellCounters, Ov002_StartChooseSpellCounterAmount, Ov002_ChooseFieldTarget },
    { 0x186e, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x186f, Ov002_ResolveCoinCallDamage, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1870, Ov002_ResolveSummonStoredFusion, Ov002_FitsSlotTributeForFusion, Ov002_CanActivateTributeForFusion, Ov002_StartChooseFusionAndTributeMaterials, 0 },
    { 0x1871, Ov002_ResolveSummonStoredFusion, Ov002_FitsSlotTributeForFusion, Ov002_CanActivateTributeForFusion, Ov002_StartChooseFusionAndTributeMaterials, 0 },
    { 0x1872, Ov002_ResolveSummonStoredFusion, Ov002_FitsSlotTributeForFusion, Ov002_CanActivateTributeForFusion, Ov002_StartChooseFusionAndTributeMaterials, 0 },
    { 0x1876, Ov002_ResolveSummonTwoDeckChoices, 0, Ov002_CanActivateSendSelfForTwoZones, Ov002_StartSendSelf, 0 },
    { 0x1878, Ov002_ResolveTossThenSelectDestruction, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1879, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateSummonFromHandOnce, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1895, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateVampireGenesis, Ov002_StartChooseAndDiscardHandCard, Ov002_ChooseListTarget },
    { 0x189a, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateTributeSelfForHandSummon, Ov002_StartTributeSelf, 0 },
    { 0x18a3, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotSendSpecifiedOwnMonster, Ov002_CanActivateSendThreeKindsForSummon, Ov002_StartSelectAndSendThreeNamedCards, 0 },
    { 0x18a4, Ov002_ResolveReviveCompleteMaterialGroup, 0, Ov002_CanActivateSendSelfForThreeInGrave, Ov002_StartSendSelf, Ov002_ChooseThreeNamedGraveCopies },
    { 0x18b3, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18ba, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18bb, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18bd, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18c6, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlTarget, Ov002_CanActivateDiscardSpellWithFreeZone, Ov002_StartMarkUseAndDiscardSpell, Ov002_ChooseFieldTarget },
    { 0x18c9, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateDiscardOncePerTurn, Ov002_StartMarkUseAndPayDiscardCost, Ov002_ChooseFieldTarget },
    { 0x18d2, Ov002_ResolveShiftingShadows, Ov002_FitsSlotShiftingShadows, Ov002_CanActivateShiftingShadows, Ov002_StartPayLifePointsAndMarkUse, 0 },
    { 0x18e8, Ov002_ResolveSendFittingSlotsAndHandToGrave, Ov002_FitsSlotDestroyExceptOwnFieldAndSource, Ov002_CanActivateSendUmiWithHandOption, Ov002_StartSendFieldSpell, 0 },
    { 0x18f0, Ov002_ResolveRevealTargetBriefly, Ov002_FitsSlotTargetOpposingSetCard, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x18f8, Ov002_ResolveClearCountersAfterDestruction, Ov002_FitsSlotDestroyOtherSpellTrap, Ov002_CanActivateRemoveByStoredCount, Ov002_StartRemoveChosenGraveCards, Ov002_ChooseDistinctFieldTargets },
    { 0x1900, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateSummonWithDeckAndSpellCost, Ov002_StartMarkUseAndDiscardSpell, 0 },
    { 0x1906, Ov002_ResolveWingedKuribohLV10, Ov002_FitsSlotOpposingAttackPosition, Ov002_CanActivateWingedKuribohLV10, Ov002_StartTributeSelf, 0 },
    { 0x1909, Ov002_ResolveSparkBlaster, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x190e, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1913, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotTargetOpposingAttackMonster, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1916, Ov002_ResolveUnionOrTurnEquippedMonster, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionOrUnmarkedEquip, Ov002_StartMarkMonsterOrChooseEffect, Ov002_ChooseUnionEquipTarget },
    { 0x1917, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x191e, Ov002_ResolveSummonRemovedTarget, 0, Ov002_CanActivateListSummonWithSpellDiscard, Ov002_StartMarkUseAndDiscardSpell, Ov002_ChooseListTarget },
    { 0x1936, Ov002_ResolveNegateAndMarkSpellOrTrap, 0, Ov002_CanActivateReplyToTargetWithHandCost, Ov002_StartDiscardByCategoryAndMarkUse, 0 },
    { 0x1941, Ov002_ResolveApplyEffectToSelf, Ov002_FitsSlotTributeByStats, 0, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x194b, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget, Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn, Ov002_ChooseUnionEquipTarget },
    { 0x1953, Ov002_ResolveSwitchTargetByPosition, Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1954, Ov002_ResolveRemoveTargetFromPlay, Ov002_FitsSlotOpposingCardTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1957, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotElementalHeroTempest, 0, Ov002_StartSelectAndSendSlot, Ov002_ChooseFieldTarget },
    { 0x1962, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap, Ov002_CanActivateOnceWithSlotCounter, Ov002_StartMarkUseAndSpendOneCounter, Ov002_ChooseFieldTarget },
    { 0x198c, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingFaceUpGroupEffect, Ov002_CanActivateWithHandSendCost, Ov002_StartSendHandCost, 0 },
    { 0x19a3, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSetSpellTrap, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x19a5, Ov002_ResolveApplyEffectToSelf, Ov002_FitsSlotTributeOtherMonster, Ov002_CanActivateOncePerTurn, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x19a9, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x19bb, Ov002_ResolveMarkOn500Damage, 0, Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, 0 },
    { 0x19c8, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget, Ov002_CanActivateOnceIfNotAttacked, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x19d5, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherAffectedCard, 0, Ov002_StartPayLifePoints, 0 },
    { 0x19d8, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateTributeEquippedForSummon, Ov002_StartTributeEquipAndMonster, 0 },
    { 0x19f1, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x19f3, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1a02, Ov002_ResolveRemoveTargetKeepingEffects, Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateOnceInAttackWithFlag19Clear, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1a04, Ov002_ResolveDestinyHeroDiamondDude, 0, Ov002_CanActivateOnceWithDeck, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1a06, Ov002_ResolveApplyPlayerEffect, 0, 0, Ov002_StartTributeSelf, 0 },
    { 0x1a09, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingAttackTarget, Ov002_CanActivateDiscardOncePerTurn, Ov002_StartMarkUseAndPayDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1a1e, Ov002_ResolveDestroyTargetIfActive, Ov002_FitsSlotDestroyOpposingCardTarget, Ov002_CanActivateWithThreeHarpiesOnce, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1a2b, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a2c, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a2d, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a2e, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a61, Ov002_ResolveApplyEffectToSelf, Ov002_FitsSlotTributeOtherMonster, Ov002_CanActivateOncePerTurn, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a67, Ov002_ResolveMausoleumOfTheEmperor, 0, Ov002_CanActivateMausoleumOfTheEmperor, Ov002_StartMausoleumOfTheEmperor, 0 },
    { 0x1a6c, Ov002_ResolveChrysalisDolphin, 0, Ov002_CanActivateChrysalisDolphin, Ov002_StartTributeSelf, 0 },
    { 0x1a6d, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateWhileUnequipped, 0, Ov002_ChooseFieldTarget },
    { 0x1a6e, Ov002_ResolveElementalHeroAquaNeos, 0, Ov002_CanActivateDiscardOnceWithEnemyHand, Ov002_StartMarkUseAndPayDiscardCost, 0 },
    { 0x1a70, Ov002_ResolveNeoSpacianAquaDolphin, 0, Ov002_CanActivateDiscardOnceWithEnemyHand, Ov002_StartMarkUseAndPayDiscardCost, 0 },
    { 0x1a71, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1a74, Ov002_ResolveCopyTargetCardId, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1a8d, Ov002_ResolveSummonFilteredDeckChoice, 0, Ov002_CanActivateMiracleJurassicEgg, Ov002_StartMiracleJurassicEgg, 0 },
    { 0x1a96, Ov002_ResolveAddTargetCounterByEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1aa0, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeMonster, Ov002_CanActivateSuperConductorTyranno, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1ad6, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateCaptureMonster, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1ad7, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateCaptureWithSlotMark, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1ad8, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlTarget, Ov002_CanActivateCaptureWithSlotMark, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1adf, Ov002_ResolveDestroyOnDieTwoThroughFive, Ov002_FitsSlotDestructibleCardTarget, Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1aef, Ov002_ResolveMoveSelfToAdjacentZone, 0, Ov002_CanActivateMoveToAdjacentZoneOnce, Ov002_StartMarkOncePerTurn, Ov002_ChooseAdjacentFreeMonsterZone },
    { 0x1af1, Ov002_ResolveMoveSelfToAdjacentZone, 0, Ov002_CanActivateMoveToAdjacentZoneOnce, Ov002_StartMarkOncePerTurn, Ov002_ChooseAdjacentFreeMonsterZone },
    { 0x1afd, Ov002_ResolveMoveTargetToAdjacentZone, Ov002_FitsSlotOwnTargetBesideFreeZone, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseTargetThenAdjacentZone },
    { 0x1b4e, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
};
