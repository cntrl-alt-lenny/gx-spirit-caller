/* gOv002_PlayerStartedEffects: the effects that the player starts.
 * Sorted by card number; Ov002_FindEffectRecord searches it. */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_start_effect.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

extern CardFunction Ov002_FitsSlotWoodlandSprite;
extern CardFunction Ov002_FitsSlotOwnOtherOrEnemyDestruction;
extern CardFunction Ov002_FitsSlotSkullLair;
extern CardFunction Ov002_FitsSlotTakeOpposingLevelThreeOrLess;
extern CardFunction Ov002_FitsSlotDestroyOpposingSetSpellTrap;
extern CardFunction Ov002_FitsSlotXYDragonCannon;
extern CardFunction Ov002_FitsSlotYZTankDragon;
extern CardFunction Ov002_FitsSlotExiledForce;
extern CardFunction Ov002_FitsSlotTributeGravekeeperExcept158C;
extern CardFunction Ov002_FitsSlotSendEquipOrDestroyEnemyMonster;
extern CardFunction Ov002_FitsSlotOtherMonster;
extern CardFunction Ov002_FitsSlotDestroyExceptOwnFieldAndSource;
extern CardFunction Ov002_FitsSlotTributeOrDestroyByTributeId;
extern CardFunction Ov002_FitsSlotOpposingSpellTrap;
extern CardFunction Ov002_FitsSlotTributeNormalNonToken;
extern CardFunction Ov002_FitsSlotArmedDragonLV5;
extern CardFunction Ov002_FitsSlotTributeForFusion;
extern CardFunction Ov002_FitsSlotShiftingShadows;
extern CardFunction Ov002_FitsSlotElementalHeroTempest;
extern CardFunction Ov002_FitsSlotDestroyOpposingAttackTarget;
extern CardFunction Ov002_FitsSlotOwnTargetBesideFreeZone;
extern CardFunction Ov002_StartTheLittleSwordsmanOfAile;
extern CardFunction Ov002_StartMarkOnceWhileFaceUp;
extern CardFunction Ov002_StartTributeEquipAndMonster;
extern CardFunction Ov002_StartInjectionFairyLily;
extern CardFunction Ov002_StartChooseTwoTributes;
extern CardFunction Ov002_StartCathedralOfNobles;
extern CardFunction Ov002_StartJowgenTheSpiritualist;
extern CardFunction Ov002_StartRemoveFromFieldOrGrave;
extern CardFunction Ov002_StartMarkSelfSetThisTurn;
extern CardFunction Ov002_StartMarkMonsterOrChooseEffect;
extern CardFunction Ov002_StartWaveMotionCannon;
extern CardFunction Ov002_StartSpendOwnSpellCounters;
extern CardFunction Ov002_StartPayLifePointsAndMarkUse;
extern CardFunction Ov002_StartMarkUseAndDiscardSpell;
extern CardFunction Ov002_StartStrikeNinja;
extern CardFunction Ov002_StartMarkUseAndRemoveFromGrave;
extern CardFunction Ov002_StartSendFieldSpell;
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
extern CardFunction Ov002_StartMarkUseAndSpendOneCounter;
extern CardFunction Ov002_StartMausoleumOfTheEmperor;
extern CardFunction Ov002_StartMiracleJurassicEgg;
extern CardFunction Ov002_CanActivateTheLittleSwordsmanOfAile;
extern CardFunction Ov002_CanActivateZeroAttackerOnce;
extern CardFunction Ov002_CanActivateWithExtraDeckCards;
extern CardFunction Ov002_CanActivateMagicalLabyrinth;
extern CardFunction Ov002_CanActivateGearGolemTheMovingFortress;
extern CardFunction Ov002_CanActivateValkyrionTheMagnaWarrior;
extern CardFunction Ov002_CanActivateInjectionFairyLily;
extern CardFunction Ov002_CanActivateWithEitherRequiredAlly;
extern CardFunction Ov002_CanActivateWithTwoTributableMonsters;
extern CardFunction Ov002_CanActivateCathedralOfNobles;
extern CardFunction Ov002_CanActivateJowgenTheSpiritualist;
extern CardFunction Ov002_CanActivateRemoveFromGraveOrField;
extern CardFunction Ov002_CanActivateTributeSelf;
extern CardFunction Ov002_CanActivateOwnBattleWithHandCost;
extern CardFunction Ov002_CanActivateMainPhaseOneDiscardOnce;
extern CardFunction Ov002_CanListSummonIfNoSpecialSummonMark;
extern CardFunction Ov002_CanActivateSelfTributeWithTwoCounters;
extern CardFunction Ov002_CanActivateSetSelfFaceDown;
extern CardFunction Ov002_CanActivateCallOfTheMummy;
extern CardFunction Ov002_CanActivateExarionUniverse;
extern CardFunction Ov002_CanActivateCardShuffle;
extern CardFunction Ov002_CanActivateRemoveTwoForSummon;
extern CardFunction Ov002_CanActivateUnionOrMainPhaseOneOption;
extern CardFunction Ov002_CanActivateUnionOrUnmarkedEquip;
extern CardFunction Ov002_CanActivateEquipWithoutExistingUnion;
extern CardFunction Ov002_CanActivateFrontlineBase;
extern CardFunction Ov002_CanActivateWaveMotionCannon;
extern CardFunction Ov002_CanActivateSpendCountersAndTribute;
extern CardFunction Ov002_CanActivateRoyalMagicalLibrary;
extern CardFunction Ov002_CanActivateTribeInfectingVirus;
extern CardFunction Ov002_CanActivateStrikeNinja;
extern CardFunction Ov002_CanActivateRemoveTwoFromGraveOnce;
extern CardFunction Ov002_CanActivateRemoveFromGraveOnce;
extern CardFunction Ov002_CanActivateOnceIfNotAttacked;
extern CardFunction Ov002_CanActivateAbyssSoldier;
extern CardFunction Ov002_CanActivateTributeWhileAheadOnLife;
extern CardFunction Ov002_CanActivateWithThreeCopiesAndTwoFits;
extern CardFunction Ov002_CanActivateBlueEyesShiningDragon;
extern CardFunction Ov002_CanActivateSendMonsterForAttackLimit;
extern CardFunction Ov002_CanActivateRedEyesBChick;
extern CardFunction Ov002_CanActivateTributeForCounterBasedSummon;
extern CardFunction Ov002_CanActivateListSummonOnceWithHand;
extern CardFunction Ov002_CanActivateLightenTheLoad;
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
extern CardFunction Ov002_CanSendUmiWithHandCardsOrFieldTargets;
extern CardFunction Ov002_CanActivateRemoveByStoredCount;
extern CardFunction Ov002_CanActivateSummonWithDeckAndSpellCost;
extern CardFunction Ov002_CanActivateWingedKuribohLV10;
extern CardFunction Ov002_CanActivateListSummonWithSpellDiscard;
extern CardFunction Ov002_CanActivateReplyToTargetWithHandCost;
extern CardFunction Ov002_CanActivateOnceWithSlotCounter;
extern CardFunction Ov002_CanActivateTributeEquippedForSummon;
extern CardFunction Ov002_CanUseOnceInAttackWithoutDamageMark;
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
extern CardFunction Ov002_ResolveTimeWizard;
extern CardFunction Ov002_ResolveZeroAttackerAttack;
extern CardFunction Ov002_ResolveRecoverPolymerization;
extern CardFunction Ov002_ResolveGoddessOfWhim;
extern CardFunction Ov002_ResolveExtraDeckChoiceToGraveOrRemove;
extern CardFunction Ov002_ResolveEquipTargetToSelf;
extern CardFunction Ov002_ResolveDestroyOnTwoOfThreeHeads;
extern CardFunction Ov002_ResolveUltimateOffering;
extern CardFunction Ov002_ResolveDestroyAgainByGraveIncrease;
extern CardFunction Ov002_ResolveCathedralOfNobles;
extern CardFunction Ov002_ResolveGain300AttackPerRemovedCard;
extern CardFunction Ov002_ResolveApplyKindFiveToFittingSlots;
extern CardFunction Ov002_ResolveNegateFromActiveSource;
extern CardFunction Ov002_ResolveReturnSelfAndSummonFirstChoice;
extern CardFunction Ov002_ResolveSetSelfAndShuffleMonsters;
extern CardFunction Ov002_ResolveSetSelfFaceDownDefence;
extern CardFunction Ov002_ResolveCallOfTheMummy;
extern CardFunction Ov002_ResolveCardShuffle;
extern CardFunction Ov002_ResolveUnionOrMarkRecordedCopy;
extern CardFunction Ov002_ResolveUnionOrTurnEquippedMonster;
extern CardFunction Ov002_ResolveRouletteBarrel;
extern CardFunction Ov002_ResolveMarkPlayerAndSummonFromList;
extern CardFunction Ov002_ResolveDestroyByDieRoll;
extern CardFunction Ov002_ResolveArchfiendsOath;
extern CardFunction Ov002_ResolveStrikeNinja;
extern CardFunction Ov002_ResolveRemoveGraveChoicesForSelfEffect;
extern CardFunction Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd;
extern CardFunction Ov002_ResolveMarkPlayerAndCheckSanctuary;
extern CardFunction Ov002_ResolveDestroyWithSanctuary;
extern CardFunction Ov002_ResolveDestroyOnThreeMatchingCoins;
extern CardFunction Ov002_ResolveNegateAndDestroyIfActive;
extern CardFunction Ov002_ResolveSendHandCardThenRevive;
extern CardFunction Ov002_ResolveSelectNewAttribute;
extern CardFunction Ov002_ResolveLightenTheLoad;
extern CardFunction Ov002_ResolveCoinCallDamage;
extern CardFunction Ov002_ResolveSummonStoredFusion;
extern CardFunction Ov002_ResolveSummonTwoDeckChoices;
extern CardFunction Ov002_ResolveTossThenSelectDestruction;
extern CardFunction Ov002_ResolveShiftingShadows;
extern CardFunction Ov002_ResolveSendSlotsAndBothHandsToGrave;
extern CardFunction Ov002_ResolveClearCountersAfterDestruction;
extern CardFunction Ov002_ResolveWingedKuribohLV10;
extern CardFunction Ov002_ResolveSparkBlaster;
extern CardFunction Ov002_ResolveMarkOn500Damage;
extern CardFunction Ov002_ResolveRemoveTargetKeepingEffects;
extern CardFunction Ov002_ResolveDestinyHeroDiamondDude;
extern CardFunction Ov002_ResolveDestroyTargetIfActive;
extern CardFunction Ov002_ResolveMausoleumOfTheEmperor;
extern CardFunction Ov002_ResolveChrysalisDolphin;
extern CardFunction Ov002_ResolveElementalHeroAquaNeos;
extern CardFunction Ov002_ResolveNeoSpacianAquaDolphin;
extern CardFunction Ov002_ResolveCopyTargetCardId;
extern CardFunction Ov002_ResolveDestroyOnDieTwoThroughFive;
extern CardFunction Ov002_ResolveMoveSelfToAdjacentZone;
extern CardFunction Ov002_ResolveMoveTargetToAdjacentZone;
extern CardFunction Ov002_ChooseThreeNamedGraveCopies;
extern CardFunction Ov002_ChooseUnionEquipTarget;
extern CardFunction Ov002_ChooseAdjacentFreeMonsterZone;
extern CardFunction Ov002_ChooseTargetThenAdjacentZone;

const CardEffect gOv002_PlayerStartedEffects[224] = {
    { TIME_WIZARD, Ov002_ResolveTimeWizard, Ov002_FitsSlotDestroyOpposingMonsters,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { CATAPULT_TURTLE, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeMonster, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { THE_LITTLE_SWORDSMAN_OF_AILE, Ov002_ResolveApplyEffectToSelf, 0,
      Ov002_CanActivateTheLittleSwordsmanOfAile, Ov002_StartTheLittleSwordsmanOfAile, 0 },
    { SANGA_OF_THE_THUNDER, Ov002_ResolveZeroAttackerAttack, 0, Ov002_CanActivateZeroAttackerOnce,
      Ov002_StartMarkOnceWhileFaceUp, Ov002_ChooseAttackingSlot },
    { KAZEJIN, Ov002_ResolveZeroAttackerAttack, 0, Ov002_CanActivateZeroAttackerOnce,
      Ov002_StartMarkOnceWhileFaceUp, Ov002_ChooseAttackingSlot },
    { SUIJIN, Ov002_ResolveZeroAttackerAttack, 0, Ov002_CanActivateZeroAttackerOnce,
      Ov002_StartMarkOnceWhileFaceUp, Ov002_ChooseAttackingSlot },
    { 0x1138, Ov002_ResolveRecoverPolymerization, 0, Ov002_CanActivateWithListableCard,
      Ov002_StartPayLifePoints, 0 },
    { CYBER_STEIN, Ov002_ResolveSummonFusionChoice, 0, Ov002_CanActivateSpecialSummonFromList,
      Ov002_StartPayLifePoints, 0 },
    { GODDESS_OF_WHIM, Ov002_ResolveGoddessOfWhim, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { 0x11a0, Ov002_ResolveExtraDeckChoiceToGraveOrRemove, 0, Ov002_CanActivateWithExtraDeckCards,
      Ov002_StartPayLifePoints, 0 },
    { CANNON_SOLDIER, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTributableMonster,
      Ov002_StartChooseOneTribute, 0 },
    { MAGICAL_LABYRINTH, Ov002_ResolveSummonDeckChoiceByPosition, 0,
      Ov002_CanActivateMagicalLabyrinth, Ov002_StartTributeEquipAndMonster, 0 },
    { RELINQUISHED, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateCaptureMonster, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { THOUSAND_EYES_RESTRICT, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateCaptureMonster, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { BARREL_DRAGON, Ov002_ResolveDestroyOnTwoOfThreeHeads,
      Ov002_FitsSlotDestroyOpposingMonsterTarget, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { HANNIBAL_NECROMANCER, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTrap,
      Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters,
      Ov002_ChooseFieldTarget },
    { GEAR_GOLEM_THE_MOVING_FORTRESS, Ov002_ResolveApplyEffectToSelf, 0,
      Ov002_CanActivateGearGolemTheMovingFortress, Ov002_StartPayLifePointsAndMarkUse, 0 },
    { ULTIMATE_OFFERING, Ov002_ResolveUltimateOffering, 0, Ov002_CanActivateUltimateOffering,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { 0x1337, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { OBELISK_THE_TORMENTOR, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateWithTwoTributableMonsters,
      Ov002_StartChooseTwoTributes, 0 },
    { VALKYRION_THE_MAGNA_WARRIOR, Ov002_ResolveReviveCompleteMaterialGroup, 0,
      Ov002_CanActivateValkyrionTheMagnaWarrior, Ov002_StartTributeSelf,
      Ov002_ChooseThreeNamedGraveCopies },
    { INJECTION_FAIRY_LILY, Ov002_ResolveApplySelfBattleEffect, 0,
      Ov002_CanActivateInjectionFairyLily, Ov002_StartInjectionFairyLily, 0 },
    { WOODLAND_SPRITE, Ov002_ResolveLifePointChanges, Ov002_FitsSlotWoodlandSprite, 0,
      Ov002_StartSelectAndSendSlot, 0 },
    { JAM_DEFENDER, Ov002_ResolveRedirectAttackToFittingTarget,
      Ov002_FitsSlotOwnFaceUpTargetByTypeOrId, Ov002_CanActivateRedirectAttackOnOwnMonster, 0,
      Ov002_ChooseFieldTarget },
    { TYPE_ZERO_MAGIC_CRUSHER, Ov002_ResolveTypeZeroMagicCrusher, 0,
      Ov002_CanActivateDiscardSpellOrPlay, Ov002_StartTypeZeroMagicCrusher, 0 },
    { 0x1436, Ov002_ResolveDestroyAgainByGraveIncrease, Ov002_FitsSlotOwnOtherOrEnemyDestruction,
      Ov002_CanActivateWithEitherRequiredAlly, 0, 0 },
    { 0x143b, Ov002_ResolveRedirectAttackToFittingTarget, Ov002_FitsSlotOwnFaceUpTargetByTypeOrId,
      Ov002_CanActivateRedirectAttackOnOwnMonster, 0, Ov002_ChooseFieldTarget },
    { 0x1449, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { AMAZON_ARCHER, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTwoTributableMonsters,
      Ov002_StartChooseTwoTributes, 0 },
    { 0x144c, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x1452, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x1455, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTwoTributableMonsters,
      Ov002_StartChooseTwoTributes, 0 },
    { THE_FORGIVING_MAIDEN, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { CATHEDRAL_OF_NOBLES, Ov002_ResolveCathedralOfNobles, Ov002_FitsSlotSendSpecifiedOwnMonster,
      Ov002_CanActivateCathedralOfNobles, Ov002_StartCathedralOfNobles, 0 },
    { ANCIENT_LAMP, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateSummonFromHandList, 0,
      0 },
    { JOWGEN_THE_SPIRITUALIST, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotSpecialSummonedMonster, Ov002_CanActivateJowgenTheSpiritualist,
      Ov002_StartJowgenTheSpiritualist, 0 },
    { 0x1482, Ov002_ResolveGain300AttackPerRemovedCard, 0, Ov002_CanActivateRemoveFromGraveOrField,
      Ov002_StartRemoveFromFieldOrGrave, 0 },
    { 0x148c, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartTributeSelf, 0 },
    { SKULL_LAIR, Ov002_ResolveSkullLair, Ov002_FitsSlotSkullLair,
      Ov002_CanActivateRemoveMonstersByLevel, Ov002_StartSkullLair, 0 },
    { FUSION_GATE, Ov002_ResolveFusionSummon, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { 0x14b6, Ov002_ResolveNegateAndMarkSpellOrTrap, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartPayLifePoints, 0 },
    { 0x14b8, Ov002_ResolveApplyKindFiveToFittingSlots, Ov002_FitsSlotTakeOpposingLevelThreeOrLess,
      Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, 0 },
    { 0x14b9, Ov002_ResolveApplyKindThreeToTarget, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, Ov002_ChooseFieldTarget },
    { SOUL_DEMOLITION, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateSoulDemolition,
      Ov002_StartOfferEffectAndApplyCost, Ov002_ChooseSoulDemolition },
    { 0x14c5, Ov002_ResolveDestroyTarget, Ov002_FitsSlotTributeOrFollowUpTarget, 0,
      Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { 0x14c7, Ov002_ResolveNegateFromActiveSource, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartPayLifePoints, 0 },
    { EXILED_FORCE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotExiledForce,
      Ov002_CanActivateTributeSelf, Ov002_StartTributeSelf, Ov002_ChooseFieldTarget },
    { 0x14d7, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateOwnBattleWithHandCost,
      Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x14dc, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateMainPhaseOneDiscardOnce,
      Ov002_StartMarkUseAndPayDiscardCost, 0 },
    { THE_DRAGONS_BEAD, Ov002_ResolveTheDragonsBead, 0, Ov002_CanActivateTheDragonsBead,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { 0x1507, Ov002_ResolveReturnSelfAndSummonFirstChoice, 0,
      Ov002_CanListSummonIfNoSpecialSummonMark, 0, 0 },
    { 0x1508, Ov002_ResolveReturnSelfAndSummonFirstChoice, 0,
      Ov002_CanListSummonIfNoSpecialSummonMark, 0, 0 },
    { ROYAL_OPPRESSION, Ov002_ResolveRoyalOppression, 0, Ov002_CanActivateRoyalOppression,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { 0x1527, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1528, Ov002_ResolveSetSelfAndShuffleMonsters, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1529, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSelfTributeWithTwoCounters,
      Ov002_StartTributeSelf, 0 },
    { SWARM_OF_SCARABS, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { SWARM_OF_LOCUSTS, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x152c, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x152d, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { GUARDIAN_SPHINX, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1533, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1534, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1535, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { CALL_OF_THE_MUMMY, Ov002_ResolveCallOfTheMummy, 0, Ov002_CanActivateCallOfTheMummy,
      Ov002_StartMarkOncePerTurn, 0 },
    { EXARION_UNIVERSE, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateExarionUniverse, 0, 0 },
    { TOON_DEFENSE, Ov002_ResolveLinkSelfToBattleSlot, 0, Ov002_CanActivateToonDefense, 0, 0 },
    { TOON_CANNON_SOLDIER, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateWithTributableMonster, Ov002_StartChooseOneTribute, 0 },
    { 0x158c, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeGravekeeperExcept158C, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { CARD_SHUFFLE, Ov002_ResolveCardShuffle, 0, Ov002_CanActivateCardShuffle,
      Ov002_StartChooseEffectAndPayCost, 0 },
    { Y_DRAGON_HEAD, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { XY_DRAGON_CANNON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotXYDragonCannon,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { Z_METAL_TANK, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { XYZ_DRAGON_CANNON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingCardTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x15bc, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateRemoveTwoForSummon,
      Ov002_StartRemoveChosenGraveCards, 0 },
    { 0x15ce, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x15cf, Ov002_ResolveUnionOrMarkRecordedCopy, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionOrMainPhaseOneOption, Ov002_StartMarkMonsterOrChooseEffect,
      Ov002_ChooseUnionEquipTarget },
    { 0x15d1, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x15d3, Ov002_ResolveUnionOrTurnEquippedMonster, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionOrUnmarkedEquip, Ov002_StartMarkMonsterOrChooseEffect,
      Ov002_ChooseUnionEquipTarget },
    { 0x15d5, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x15d6, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x15d7, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x15d8, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateEquipWithoutExistingUnion, 0, Ov002_ChooseFieldTarget },
    { ROULETTE_BARREL, Ov002_ResolveRouletteBarrel, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { 0x15e0, Ov002_ResolveMarkPlayerAndSummonFromList, 0,
      Ov002_CanActivateTributeSelfToSpecialSummon, Ov002_StartTributeSelf, 0 },
    { FRONTLINE_BASE, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateFrontlineBase,
      Ov002_StartMarkOncePerTurn, 0 },
    { WAVE_MOTION_CANNON, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWaveMotionCannon,
      Ov002_StartWaveMotionCannon, 0 },
    { XZ_TANK_CANNON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSetSpellTrap,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { YZ_TANK_DRAGON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotYZTankDragon,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { DARK_PALADIN, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartDiscardCost, 0 },
    { 0x1610, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSpendCountersAndTribute,
      Ov002_StartTributeSelf, 0 },
    { SKILLED_DARK_MAGICIAN, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateSpendCountersAndTribute, Ov002_StartTributeSelf, 0 },
    { 0x1615, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget,
      Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters,
      Ov002_ChooseFieldTarget },
    { BREAKER_THE_MAGICAL_WARRIOR, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters,
      Ov002_ChooseFieldTarget },
    { MAGICAL_SCIENTIST, Ov002_ResolveSummonFusionWithEffectId, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, 0 },
    { ROYAL_MAGICAL_LIBRARY, Ov002_ResolveDrawCards, 0, Ov002_CanActivateRoyalMagicalLibrary,
      Ov002_StartSpendOwnSpellCounters, 0 },
    { TRIBE_INFECTING_VIRUS, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, Ov002_CanActivateTribeInfectingVirus,
      Ov002_StartDiscardCost, Ov002_ChooseMonsterType },
    { KOITSU, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { PITCH_BLACK_POWER_STONE, Ov002_ResolvePitchBlackPowerStone, Ov002_FitsSlotSpellCounterTarget,
      Ov002_CanActivatePitchBlackPowerStone, Ov002_StartPitchBlackPowerStone,
      Ov002_ChoosePitchBlackPowerStone },
    { MASS_DRIVER, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTributableMonster,
      Ov002_StartChooseOneTribute, 0 },
    { 0x164b, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSendEquipOrDestroyEnemyMonster, 0,
      Ov002_StartSelectAndSendSlot, Ov002_ChooseFieldTarget },
    { SASUKE_SAMURAI_2, Ov002_ResolveApplyPlayerZeroEffect, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartPayLifePointsAndMarkUse, 0 },
    { 0x1693, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x1695, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherMonster,
      Ov002_CanActivateSpendOwnSpellCounters, Ov002_StartSpendOwnSpellCounters, 0 },
    { 0x1696, Ov002_ResolveDestroyByDieRoll, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { ARCHFIENDS_OATH, Ov002_ResolveArchfiendsOath, 0, Ov002_CanActivateOnceWithDeck,
      Ov002_StartPayLifePointsAndMarkUse, Ov002_ChooseDeclaredCardName },
    { CHIRON_THE_MAGE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget,
      Ov002_CanActivateDiscardSpellOnce, Ov002_StartMarkUseAndDiscardSpell,
      Ov002_ChooseFieldTarget },
    { STRIKE_NINJA, Ov002_ResolveStrikeNinja, 0, Ov002_CanActivateStrikeNinja,
      Ov002_StartStrikeNinja, 0 },
    { 0x16c0, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateRemoveTwoFromGraveOnce, Ov002_StartMarkUseAndRemoveFromGrave,
      Ov002_ChooseFieldTarget },
    { 0x16c4, Ov002_ResolveRemoveGraveChoicesForSelfEffect, 0,
      Ov002_CanActivateRemoveFromGraveOnce, Ov002_StartMarkOncePerTurn, 0 },
    { CHAOS_SORCERER, Ov002_ResolveRemoveTargetFromPlay, Ov002_FitsSlotFaceUpMonsterTarget,
      Ov002_CanActivateOnceIfNotAttacked, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, Ov002_ResolveRemoveTargetFromPlay,
      Ov002_FitsSlotMonsterTarget, Ov002_CanActivateOnceIfNotAttacked, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseFieldTarget },
    { CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END, Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd, 0, 0,
      Ov002_StartPayLifePoints, 0 },
    { STEALTH_BIRD, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x1702, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeByStats, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1707, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyExceptOwnFieldAndSource,
      Ov002_CanActivateSendFaceUpUmi, Ov002_StartSendFieldSpell, 0 },
    { ORCA_MEGA_FORTRESS_OF_DARKNESS, Ov002_ResolveDestroyTarget,
      Ov002_FitsSlotTributeOrDestroyByTributeId, 0, Ov002_StartSelectAndTributeMonster,
      Ov002_ChooseFieldTarget },
    { ABYSS_SOLDIER, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotDestructibleCardTarget,
      Ov002_CanActivateAbyssSoldier, Ov002_StartChooseAndDiscardHandCard,
      Ov002_ChooseFieldTarget },
    { 0x173f, Ov002_ResolveMarkPlayerAndCheckSanctuary, 0,
      Ov002_CanActivateTributeWhileAheadOnLife, Ov002_StartTributeSelf, 0 },
    { 0x1741, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSummonWithZoneAndDeckOrList,
      Ov002_StartPayLifePoints, 0 },
    { 0x1748, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawWithHandCost,
      Ov002_StartChooseAndSendHandCard, 0 },
    { BLOWBACK_DRAGON, Ov002_ResolveDestroyOnTwoOfThreeHeads,
      Ov002_FitsSlotDestroyOpposingCardTarget, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1753, Ov002_ResolveDestroyTarget, Ov002_FitsSlotTributeOrFollowUpTarget, 0,
      Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { 0x1754, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotOpposingSpellTrap,
      Ov002_CanActivateWithListableOtherHandCard, Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x1758, Ov002_ResolveDestroyWithSanctuary, Ov002_FitsSlotDestroyOpposingMonsters,
      Ov002_CanActivateWithListableOtherHandCard, Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x178f, Ov002_ResolveDestroyOnThreeMatchingCoins, Ov002_FitsSlotDestroyOpposingMonsters,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1790, Ov002_ResolveDrawCards, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateWithThreeCopiesAndTwoFits, Ov002_StartChooseTwoOrThreeTributes, 0 },
    { 0x179b, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeNormalNonToken, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { 0x17bc, Ov002_ResolveRemoveFittingSlotsOrBurySelf, Ov002_FitsSlotOtherAffectedCard, 0,
      Ov002_StartPayLifePoints, 0 },
    { BLUE_EYES_SHINING_DRAGON, Ov002_ResolveNegateAndMarkSpellOrTrap, 0,
      Ov002_CanActivateBlueEyesShiningDragon, 0, 0 },
    { 0x17c6, Ov002_ResolveNegateAndDestroyIfActive, 0, Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { HORUS_THE_BLACK_FLAME_DRAGON_LV8, Ov002_ResolveNegateAndDestroyIfActive, 0,
      Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { ARMED_DRAGON_LV5, Ov002_ResolveDestroyTarget, Ov002_FitsSlotArmedDragonLV5,
      Ov002_CanActivateSendMonsterForAttackLimit, Ov002_StartSendHandMonsterAndStoreAttack,
      Ov002_ChooseFieldTarget },
    { ARMED_DRAGON_LV7, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingUpToAttack,
      Ov002_CanActivateSendMonsterForAttackLimit, Ov002_StartSendHandMonsterAndStoreAttack, 0 },
    { RED_EYES_B_CHICK, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateRedEyesBChick,
      Ov002_StartSendSelf, 0 },
    { 0x17e1, Ov002_ResolveLifePointChanges, Ov002_FitsSlotOwnFaceUpMonsterByRule, 0,
      Ov002_StartSelectAndSendSlot, 0 },
    { 0x1810, Ov002_ResolveSummonTokens, 0, Ov002_CanActivateTributeForCounterBasedSummon,
      Ov002_StartTributeSelfAndReadCounter, 0 },
    { 0x1820, Ov002_ResolveSendHandCardThenRevive, 0, Ov002_CanActivateListSummonOnceWithHand,
      Ov002_StartMarkOncePerTurn, Ov002_ChooseListTarget },
    { 0x1821, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateTributeSelfForHandSummon,
      Ov002_StartTributeSelf, 0 },
    { HEAVY_MECH_SUPPORT_PLATFORM, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x1835, Ov002_ResolveApplySelfSlotEffect, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateOncePerTurn, Ov002_StartChooseTributesAndMarkUse, 0 },
    { 0x183a, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartTributeSelf, 0 },
    { 0x183b, Ov002_ResolveSelectNewAttribute, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { LIGHTEN_THE_LOAD, Ov002_ResolveLightenTheLoad, 0, Ov002_CanActivateLightenTheLoad,
      Ov002_StartMarkOncePerTurn, 0 },
    { ASTRAL_BARRIER, Ov002_ResolveLinkSelfToBattleSlot, 0, Ov002_CanActivateAstralBarrier, 0, 0 },
    { 0x1855, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateOnceInAttackPosition, Ov002_StartSelectAndTributeMonster, 0 },
    { HAND_OF_NEPHTHYS, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotTributeOtherMonster,
      Ov002_CanActivateHandOfNephthys, Ov002_StartHandOfNephthys, 0 },
    { 0x1863, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x186a, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateWithSpellCounters, Ov002_StartChooseSpellCounterAmount,
      Ov002_ChooseFieldTarget },
    { 0x186e, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x186f, Ov002_ResolveCoinCallDamage, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { THE_LIGHT_HEX_SEALED_FUSION, Ov002_ResolveSummonStoredFusion, Ov002_FitsSlotTributeForFusion,
      Ov002_CanActivateTributeForFusion, Ov002_StartChooseFusionAndTributeMaterials, 0 },
    { THE_DARK_HEX_SEALED_FUSION, Ov002_ResolveSummonStoredFusion, Ov002_FitsSlotTributeForFusion,
      Ov002_CanActivateTributeForFusion, Ov002_StartChooseFusionAndTributeMaterials, 0 },
    { THE_EARTH_HEX_SEALED_FUSION, Ov002_ResolveSummonStoredFusion, Ov002_FitsSlotTributeForFusion,
      Ov002_CanActivateTributeForFusion, Ov002_StartChooseFusionAndTributeMaterials, 0 },
    { 0x1876, Ov002_ResolveSummonTwoDeckChoices, 0, Ov002_CanActivateSendSelfForTwoZones,
      Ov002_StartSendSelf, 0 },
    { 0x1878, Ov002_ResolveTossThenSelectDestruction, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { 0x1879, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateSummonFromHandOnce,
      Ov002_StartMarkOncePerTurn, 0 },
    { VAMPIRE_GENESIS, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateVampireGenesis,
      Ov002_StartChooseAndDiscardHandCard, Ov002_ChooseListTarget },
    { KAIBAMAN, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateTributeSelfForHandSummon,
      Ov002_StartTributeSelf, 0 },
    { 0x18a3, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotSendSpecifiedOwnMonster,
      Ov002_CanActivateSendThreeKindsForSummon, Ov002_StartSelectAndSendThreeNamedCards, 0 },
    { 0x18a4, Ov002_ResolveReviveCompleteMaterialGroup, 0,
      Ov002_CanActivateSendSelfForThreeInGrave, Ov002_StartSendSelf,
      Ov002_ChooseThreeNamedGraveCopies },
    { MOAI_INTERCEPTOR_CANNONS, Ov002_ResolveSetSelfFaceDownDefence, 0,
      Ov002_CanActivateSetSelfFaceDown, Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18ba, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18bb, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18bd, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x18c6, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateDiscardSpellWithFreeZone, Ov002_StartMarkUseAndDiscardSpell,
      Ov002_ChooseFieldTarget },
    { ELEMENTAL_HERO_THUNDER_GIANT, Ov002_ResolveDestroyTarget,
      Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateDiscardOncePerTurn,
      Ov002_StartMarkUseAndPayDiscardCost, Ov002_ChooseFieldTarget },
    { SHIFTING_SHADOWS, Ov002_ResolveShiftingShadows, Ov002_FitsSlotShiftingShadows,
      Ov002_CanActivateShiftingShadows, Ov002_StartPayLifePointsAndMarkUse, 0 },
    { 0x18e8, Ov002_ResolveSendSlotsAndBothHandsToGrave,
      Ov002_FitsSlotDestroyExceptOwnFieldAndSource, Ov002_CanSendUmiWithHandCardsOrFieldTargets,
      Ov002_StartSendFieldSpell, 0 },
    { 0x18f0, Ov002_ResolveRevealTargetBriefly, Ov002_FitsSlotTargetOpposingSetCard,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x18f8, Ov002_ResolveClearCountersAfterDestruction, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateRemoveByStoredCount, Ov002_StartRemoveChosenGraveCards,
      Ov002_ChooseDistinctFieldTargets },
    { 0x1900, Ov002_ResolveSummonDeckChoiceByPosition, 0,
      Ov002_CanActivateSummonWithDeckAndSpellCost, Ov002_StartMarkUseAndDiscardSpell, 0 },
    { WINGED_KURIBOH_LV10, Ov002_ResolveWingedKuribohLV10, Ov002_FitsSlotOpposingAttackPosition,
      Ov002_CanActivateWingedKuribohLV10, Ov002_StartTributeSelf, 0 },
    { SPARK_BLASTER, Ov002_ResolveSparkBlaster, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x190e, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1913, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotTargetOpposingAttackMonster,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1916, Ov002_ResolveUnionOrTurnEquippedMonster, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionOrUnmarkedEquip, Ov002_StartMarkMonsterOrChooseEffect,
      Ov002_ChooseUnionEquipTarget },
    { DOITSU, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x191e, Ov002_ResolveSummonRemovedTarget, 0, Ov002_CanActivateListSummonWithSpellDiscard,
      Ov002_StartMarkUseAndDiscardSpell, Ov002_ChooseListTarget },
    { 0x1936, Ov002_ResolveNegateAndMarkSpellOrTrap, 0, Ov002_CanActivateReplyToTargetWithHandCost,
      Ov002_StartDiscardByCategoryAndMarkUse, 0 },
    { 0x1941, Ov002_ResolveApplyEffectToSelf, Ov002_FitsSlotTributeByStats, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { 0x194b, Ov002_ResolveUnionEquipOrSummon, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateUnionEquipOrSummon, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseUnionEquipTarget },
    { 0x1953, Ov002_ResolveSwitchTargetByPosition, Ov002_FitsSlotOpposingMonsterTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1954, Ov002_ResolveRemoveTargetFromPlay, Ov002_FitsSlotOpposingCardTarget,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { ELEMENTAL_HERO_TEMPEST, Ov002_ResolveLinkTargetToActiveMonster,
      Ov002_FitsSlotElementalHeroTempest, 0, Ov002_StartSelectAndSendSlot,
      Ov002_ChooseFieldTarget },
    { 0x1962, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateOnceWithSlotCounter, Ov002_StartMarkUseAndSpendOneCounter,
      Ov002_ChooseFieldTarget },
    { ARMED_DRAGON_LV10, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingFaceUpGroupEffect,
      Ov002_CanActivateWithHandSendCost, Ov002_StartSendHandCost, 0 },
    { URIA_LORD_OF_SEARING_FLAMES, Ov002_ResolveDestroyTarget,
      Ov002_FitsSlotDestroyOpposingSetSpellTrap, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { RAVIEL_LORD_OF_PHANTASMS, Ov002_ResolveApplyEffectToSelf, Ov002_FitsSlotTributeOtherMonster,
      Ov002_CanActivateOncePerTurn, Ov002_StartSelectAndTributeMonster, 0 },
    { CYBER_LASER_DRAGON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x19bb, Ov002_ResolveMarkOn500Damage, 0, Ov002_CanActivateTributeSelf,
      Ov002_StartTributeSelf, 0 },
    { 0x19c8, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget,
      Ov002_CanActivateOnceIfNotAttacked, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { DEMISE_KING_OF_ARMAGEDDON, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherAffectedCard,
      0, Ov002_StartPayLifePoints, 0 },
    { 0x19d8, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateTributeEquippedForSummon,
      Ov002_StartTributeEquipAndMonster, 0 },
    { 0x19f1, Ov002_ResolveSetSelfFaceDownDefence, 0, Ov002_CanActivateSetSelfFaceDown,
      Ov002_StartMarkSelfSetThisTurn, 0 },
    { 0x19f3, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1a02, Ov002_ResolveRemoveTargetKeepingEffects, Ov002_FitsSlotOpposingMonsterTarget,
      Ov002_CanUseOnceInAttackWithoutDamageMark, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseFieldTarget },
    { DESTINY_HERO_DIAMOND_DUDE, Ov002_ResolveDestinyHeroDiamondDude, 0,
      Ov002_CanActivateOnceWithDeck, Ov002_StartMarkOncePerTurn, 0 },
    { 0x1a06, Ov002_ResolveApplyPlayerEffect, 0, 0, Ov002_StartTributeSelf, 0 },
    { 0x1a09, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingAttackTarget,
      Ov002_CanActivateDiscardOncePerTurn, Ov002_StartMarkUseAndPayDiscardCost,
      Ov002_ChooseFieldTarget },
    { 0x1a1e, Ov002_ResolveDestroyTargetIfActive, Ov002_FitsSlotDestroyOpposingCardTarget,
      Ov002_CanActivateWithThreeHarpiesOnce, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1a2b, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a2c, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a2d, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1a2e, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSummonFromHandOnce, Ov002_StartSelectAndTributeMonster, 0 },
    { DESTINY_HERO_DASHER, Ov002_ResolveApplyEffectToSelf, Ov002_FitsSlotTributeOtherMonster,
      Ov002_CanActivateOncePerTurn, Ov002_StartSelectAndTributeMonster, 0 },
    { MAUSOLEUM_OF_THE_EMPEROR, Ov002_ResolveMausoleumOfTheEmperor, 0,
      Ov002_CanActivateMausoleumOfTheEmperor, Ov002_StartMausoleumOfTheEmperor, 0 },
    { CHRYSALIS_DOLPHIN, Ov002_ResolveChrysalisDolphin, 0, Ov002_CanActivateChrysalisDolphin,
      Ov002_StartTributeSelf, 0 },
    { 0x1a6d, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateWhileUnequipped, 0, Ov002_ChooseFieldTarget },
    { ELEMENTAL_HERO_AQUA_NEOS, Ov002_ResolveElementalHeroAquaNeos, 0,
      Ov002_CanActivateDiscardOnceWithEnemyHand, Ov002_StartMarkUseAndPayDiscardCost, 0 },
    { NEO_SPACIAN_AQUA_DOLPHIN, Ov002_ResolveNeoSpacianAquaDolphin, 0,
      Ov002_CanActivateDiscardOnceWithEnemyHand, Ov002_StartMarkUseAndPayDiscardCost, 0 },
    { 0x1a71, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartMarkOncePerTurn, 0 },
    { 0x1a74, Ov002_ResolveCopyTargetCardId, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { MIRACLE_JURASSIC_EGG, Ov002_ResolveSummonFilteredDeckChoice, 0,
      Ov002_CanActivateMiracleJurassicEgg, Ov002_StartMiracleJurassicEgg, 0 },
    { 0x1a96, Ov002_ResolveAddTargetCounterByEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { SUPER_CONDUCTOR_TYRANNO, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeMonster,
      Ov002_CanActivateSuperConductorTyranno, Ov002_StartSelectAndTributeMonster, 0 },
    { 0x1ad6, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateCaptureMonster, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1ad7, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateCaptureWithSlotMark, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1ad8, Ov002_ResolveEquipTargetToSelf, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateCaptureWithSlotMark, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
    { 0x1adf, Ov002_ResolveDestroyOnDieTwoThroughFive, Ov002_FitsSlotDestructibleCardTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { 0x1aef, Ov002_ResolveMoveSelfToAdjacentZone, 0, Ov002_CanActivateMoveToAdjacentZoneOnce,
      Ov002_StartMarkOncePerTurn, Ov002_ChooseAdjacentFreeMonsterZone },
    { 0x1af1, Ov002_ResolveMoveSelfToAdjacentZone, 0, Ov002_CanActivateMoveToAdjacentZoneOnce,
      Ov002_StartMarkOncePerTurn, Ov002_ChooseAdjacentFreeMonsterZone },
    { 0x1afd, Ov002_ResolveMoveTargetToAdjacentZone, Ov002_FitsSlotOwnTargetBesideFreeZone,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn,
      Ov002_ChooseTargetThenAdjacentZone },
    { 0x1b4e, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget,
      Ov002_CanActivateOncePerTurn, Ov002_StartMarkOncePerTurn, Ov002_ChooseFieldTarget },
};
