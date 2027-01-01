/* gOv002_Category2EffectRecords: the effects that start by themselves, for a card elsewhere (hand,
 * Graveyard). Sorted by card number; Ov002_FindEffectRecord searches it. */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_start_effect.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

extern CardFunction Ov002_FitsSlotFaceUpWithKindFourEffect;
extern CardFunction Ov002_StartDiscardSelfFromHand;
extern CardFunction Ov002_StartAxeOfDespair;
extern CardFunction Ov002_StartOptionalGraveReturnWithMark;
extern CardFunction Ov002_StartParasiteParacide;
extern CardFunction Ov002_StartOptionalBattleLossPayment;
extern CardFunction Ov002_StartRequireSpecialSummon;
extern CardFunction Ov002_StartRequireSummonFromList;
extern CardFunction Ov002_StartHelpoemer;
extern CardFunction Ov002_StartSendSelfFromHand;
extern CardFunction Ov002_StartMarkCopy16BE;
extern CardFunction Ov002_StartManticoreOfDarkness;
extern CardFunction Ov002_StartOptionalRemoveSelfFromGrave;
extern CardFunction Ov002_StartKingOfTheSkullServants;
extern CardFunction Ov002_StartForestGuardGreenBaboon;
extern CardFunction Ov002_StartDandylion;
extern CardFunction Ov002_StartSendSelfAndChosenHandCard;
extern CardFunction Ov002_StartOptionalTributeAllOwnMonsters;
extern CardFunction Ov002_StartDestinyHeroDasher;
extern CardFunction Ov002_StartRemoveSelfFromGrave;
extern CardFunction Ov002_CanActivateKuriboh;
extern CardFunction Ov002_CanActivateAxeOfDespair;
extern CardFunction Ov002_CanActivateLastWill;
extern CardFunction Ov002_CanActivateBattleLossOrStandbyRevival;
extern CardFunction Ov002_CanActivateDimensionhole;
extern CardFunction Ov002_CanActivateReviveStoredMonster;
extern CardFunction Ov002_CanActivateDarkNecrofear;
extern CardFunction Ov002_CanActivateStandbySelfRevival;
extern CardFunction Ov002_CanActivateHelpoemer;
extern CardFunction Ov002_CanActivateReplyToUserDiscard;
extern CardFunction Ov002_CanActivateReturnRemovedCopy;
extern CardFunction Ov002_CanActivateDifferentDimensionGate;
extern CardFunction Ov002_CanActivateOnNamedMonsterSentToGrave;
extern CardFunction Ov002_CanActivateWithUnmarkedCopy;
extern CardFunction Ov002_CanActivateManticoreOfDarkness;
extern CardFunction Ov002_CanActivateReplyToForcedDiscard;
extern CardFunction Ov002_CanActivateKingOfTheSwamp;
extern CardFunction Ov002_CanActivateReviveSelf;
extern CardFunction Ov002_CanActivateNecklaceOfCommand;
extern CardFunction Ov002_CanActivateReturnUnmarkedRemovedSelf;
extern CardFunction Ov002_CanActivateDivineSwordPhoenixBlade;
extern CardFunction Ov002_CanActivateOnEnemyAttackAcrossSides;
extern CardFunction Ov002_CanActivateOxygeddon;
extern CardFunction Ov002_CanActivateTreebornFrog;
extern CardFunction Ov002_CanActivateDuringEnemyBattlePhase;
extern CardFunction Ov002_CanActivateDestinyHeroFearMonger;
extern CardFunction Ov002_CanActivateSummonWithGraveCopyAndDeck;
extern CardFunction Ov002_CanActivateGraveReplyToSpecificAttack;
extern CardFunction Ov002_ResolveKuriboh;
extern CardFunction Ov002_ResolvePenguinKnight;
extern CardFunction Ov002_ResolveReturnSelfToDeckTop;
extern CardFunction Ov002_ResolveSearchDeckForMoreCopies;
extern CardFunction Ov002_ResolveKryuel;
extern CardFunction Ov002_ResolveTwinHeadedBehemoth;
extern CardFunction Ov002_ResolveRevivalJam;
extern CardFunction Ov002_ResolveEquipSelfFromGrave;
extern CardFunction Ov002_ResolveEquipFromDeck;
extern CardFunction Ov002_ResolveReviveStoredCopy;
extern CardFunction Ov002_ResolveMarieTheFallenOne;
extern CardFunction Ov002_ResolveDarkNecrofear;
extern CardFunction Ov002_ResolveTakeMonsterFromOpposingHand;
extern CardFunction Ov002_ResolveSuperRejuvenation;
extern CardFunction Ov002_ResolveShuffleOpponentGraveTargets;
extern CardFunction Ov002_ResolveAgido;
extern CardFunction Ov002_ResolveInspectAndReorderDeckTop;
extern CardFunction Ov002_ResolveDarkCoffin;
extern CardFunction Ov002_ResolveHelpoemer;
extern CardFunction Ov002_ResolveDestroyBattlePartner;
extern CardFunction Ov002_ResolveReviveRecordedMonster;
extern CardFunction Ov002_ResolveShuffleSelfFromGraveIntoDeck;
extern CardFunction Ov002_ResolveReviveSingleListedCopy;
extern CardFunction Ov002_ResolveRestoreRemovedCopyOrBury;
extern CardFunction Ov002_ResolveDealRecordedAttackDamage;
extern CardFunction Ov002_ResolveNegateDestroyAndDraw;
extern CardFunction Ov002_ResolveSearchBothDecksToHand;
extern CardFunction Ov002_ResolveRecoverStoredGraveCopy;
extern CardFunction Ov002_ResolveSummonHandChoicesInGroup;
extern CardFunction Ov002_ResolveSummonSelfFromHand;
extern CardFunction Ov002_ResolveNecklaceOfCommand;
extern CardFunction Ov002_ResolveMarkPlayerOrReviveSelf;
extern CardFunction Ov002_ResolveForestGuardGreenBaboon;
extern CardFunction Ov002_ResolveOjamagic;
extern CardFunction Ov002_ResolveReviveSelfAndReturnHandCards;
extern CardFunction Ov002_ResolveReviveSelfThenDestroyTargets;
extern CardFunction Ov002_ResolveMagicalBlast;
extern CardFunction Ov002_ResolveTreebornFrog;
extern CardFunction Ov002_ResolveSummonByHandIdAndMarkCopy;
extern CardFunction Ov002_ResolveDestinyHeroDasher;
extern CardFunction Ov002_ResolveAddTwoCountersToFittingSlots;
extern CardFunction Ov002_ResolvePreventDefenderBattleDestruction;
extern CardFunction Ov002_ChooseLinkedCopyFromEffect;
extern CardFunction Ov002_ChooseGraveTargetByOtherPlayer;
extern CardFunction Ov002_ChooseRecordedCopyInGrave;
extern CardFunction Ov002_ChooseFlint;
extern CardFunction Ov002_ChooseWaterDragon;
extern CardFunction Ov002_ChooseUpToTwoWithSeparatePrompts;
extern CardFunction Ov002_ChooseDefendingSlot;

const CardEffect gOv002_Category2EffectRecords[193] = {
    { SANGAN, Ov002_ResolveAddDeckChoiceToHand, 0, 0, 0, 0 },
    { KURIBOH, Ov002_ResolveKuriboh, 0, Ov002_CanActivateKuriboh, Ov002_StartDiscardSelfFromHand,
      0 },
    { PENGUIN_KNIGHT, Ov002_ResolvePenguinKnight, 0, 0, 0, 0 },
    { AXE_OF_DESPAIR, Ov002_ResolveReturnSelfToDeckTop, 0, Ov002_CanActivateAxeOfDespair,
      Ov002_StartAxeOfDespair, 0 },
    { BLACK_PENDANT, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { HORN_OF_LIGHT, Ov002_ResolveReturnSelfToDeckTop, 0, 0, Ov002_StartOptionalLifePointCost, 0 },
    { HORN_OF_THE_UNICORN, Ov002_ResolveReturnSelfToDeckTop, 0, 0, 0, 0 },
    { MALEVOLENT_NUZZLER, Ov002_ResolveReturnSelfToDeckTop, 0, 0, Ov002_StartOptionalLifePointCost,
      0 },
    { THUNDER_DRAGON, Ov002_ResolveSearchDeckForMoreCopies, 0, Ov002_CanActivateWithCardsInOwnDeck,
      Ov002_StartDiscardSelfFromHand, 0 },
    { 0x1174, Ov002_ResolveGain3000OrLose5000OrBoth, 0, 0,
      Ov002_StartCheckSourceAndQueueActivation, 0 },
    { 0x1175, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { SINISTER_SERPENT, Ov002_ResolveRecoverSelfFromGrave, 0, 0,
      Ov002_StartOptionalGraveReturnWithMark, 0 },
    { 0x1185, Ov002_ResolveReturnSelfToDeckTop, 0, 0, 0, 0 },
    { 0x11bc, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { WITCH_OF_THE_BLACK_FOREST, Ov002_ResolveAddDeckChoiceToHand, 0, 0, 0, 0 },
    { CHIMERA_THE_FLYING_MYTHICAL_BEAST, Ov002_ResolveReviveGraveTarget, 0,
      Ov002_CanActivateWithListableCard, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { PARASITE_PARACIDE, Ov002_ResolveParasiteParacide, 0, 0, Ov002_StartParasiteParacide, 0 },
    { SKULL_MARK_LADYBUG, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { PINCH_HOPPER, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { SWORD_OF_DEEP_SEATED, Ov002_ResolveReturnSelfToDeckTop, 0, 0, 0, 0 },
    { THE_UNHAPPY_MAIDEN, Ov002_ResolveTheUnhappyMaiden, 0, 0, 0, 0 },
    { LAST_WILL, Ov002_ResolveLastWill, 0, Ov002_CanActivateLastWill, 0, 0 },
    { GIANT_RAT, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0, Ov002_StartOptionalSpecialSummon,
      0 },
    { UFO_TURTLE, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0, Ov002_StartOptionalSpecialSummon,
      0 },
    { GIANT_GERM, Ov002_ResolveSummonCopiesAfterLifeChange, 0, 0, 0, 0 },
    { NIMBLE_MOMONGA, Ov002_ResolveSummonCopiesAfterLifeChange, 0, 0, 0, 0 },
    { 0x133b, Ov002_ResolveReviveBothOnOffFieldTrigger, 0, 0,
      Ov002_StartCheckSourceAndQueueActivation, Ov002_ChooseGraveTargetsForBothPlayers },
    { SHINING_ANGEL, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { MOTHER_GRIZZLY, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { FLYING_KAMAKIRI_1, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { MYSTIC_TOMATO, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { BIRDFACE, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalSpecialSummon,
      0 },
    { KRYUEL, Ov002_ResolveKryuel, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { SERPENTINE_PRINCESS, Ov002_ResolveSummonFilteredDeckChoice, 0, 0, 0, 0 },
    { TWIN_HEADED_BEHEMOTH, Ov002_ResolveTwinHeadedBehemoth, 0,
      Ov002_CanActivateReviveUnmarkedSelf, 0, 0 },
    { SLATE_WARRIOR, Ov002_ResolveMarkFittingMonsterSlots, Ov002_FitsSlotFaceUpWithKindFourEffect,
      0, 0, 0 },
    { ELECTROMAGNETIC_BAGWORM, Ov002_ResolveMarkFittingMonsterSlots,
      Ov002_FitsSlotFaceUpWithKindFourEffect, 0, 0, 0 },
    { RIGRAS_LEEVER, Ov002_ResolveMarkFittingMonsterSlots, Ov002_FitsSlotFaceUpWithKindFourEffect,
      0, 0, 0 },
    { REVIVAL_JAM, Ov002_ResolveRevivalJam, 0, Ov002_CanActivateBattleLossOrStandbyRevival,
      Ov002_StartOptionalBattleLossPayment, 0 },
    { ARCHFIEND_OF_GILFER, Ov002_ResolveEquipSelfFromGrave, Ov002_FitsSlotEquipTarget, 0,
      Ov002_StartOptionalAfterCardChecks, Ov002_ChooseFieldTarget },
    { 0x13e9, Ov002_ResolveEquipFromDeck, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { RETURN_OF_THE_DOOMED, Ov002_ResolveReturnOfTheDoomed, 0, Ov002_CanActivateWithListableCard,
      0, 0 },
    { DIMENSIONHOLE, Ov002_ResolveDimensionhole, 0, Ov002_CanActivateDimensionhole, 0, 0 },
    { 0x1415, Ov002_ResolveReviveStoredCopy, 0, Ov002_CanActivateReviveStoredMonster, 0,
      Ov002_ChooseLinkedCopyFromEffect },
    { 0x1435, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1445, Ov002_ResolveSearchOrScaleAttackByCopyCount, 0, 0,
      Ov002_StartOptionalAfterCardChecks, 0 },
    { 0x1449, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x144c, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { 0x1452, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { THE_FORGIVING_MAIDEN, Ov002_ResolveChooseGraveRecoveryOrReturn, 0,
      Ov002_CanActivateSelfTributeOrMarkedRecovery, Ov002_StartTributeSelfOrClearEffect, 0 },
    { MARIE_THE_FALLEN_ONE, Ov002_ResolveMarieTheFallenOne, 0, 0, 0, 0 },
    { DARK_NECROFEAR, Ov002_ResolveDarkNecrofear, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateDarkNecrofear, 0, Ov002_ChooseFieldTarget },
    { DARK_MAGICIAN_S_TOME_OF_BLACK_MAGIC, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x14ab, Ov002_ResolveTakeMonsterFromOpposingHand, 0,
      Ov002_CanActivateWithCardsInOpposingHand, Ov002_StartOptionalLifePointCost, 0 },
    { 0x14ba, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateSummonWithNonemptyDeck,
      0, 0 },
    { 0x14dd, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0, Ov002_StartRequireSpecialSummon, 0 },
    { SUPER_REJUVENATION, Ov002_ResolveSuperRejuvenation, 0, 0, 0, 0 },
    { 0x14e7, Ov002_ResolveShuffleOpponentGraveTargets, 0, Ov002_CanActivateWithTwoListableCards,
      0, Ov002_ChooseMultipleListTargets },
    { 0x14e9, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { ZOLGA, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { AGIDO, Ov002_ResolveAgido, 0, 0, Ov002_StartRequireSpecialSummon, 0 },
    { 0x14fd, Ov002_ResolveInspectAndReorderDeckTop, 0, 0, 0, 0 },
    { THE_SECRET_OF_THE_BANDIT, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { VAMPIRE_LORD, Ov002_ResolveReviveOrSendChosenDeckKind, 0,
      Ov002_CanActivateStandbySelfRevival, 0, 0 },
    { PYRAMID_TURTLE, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { STATUE_OF_THE_WICKED, Ov002_ResolveSummonSingleToken, 0, 0, 0, 0 },
    { DARK_COFFIN, Ov002_ResolveDarkCoffin, 0, 0, 0, 0 },
    { 0x156b, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateStandbySelfRevival, 0, 0 },
    { NEWDORIA, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x156d, Ov002_ResolveReviveGraveTarget, 0, 0, Ov002_StartRequireSummonFromList,
      Ov002_ChooseListTarget },
    { HELPOEMER, Ov002_ResolveHelpoemer, 0, Ov002_CanActivateHelpoemer, Ov002_StartHelpoemer, 0 },
    { 0x158a, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateReplyToUserDiscard,
      Ov002_StartSendSelfFromHand, 0 },
    { 0x1591, Ov002_ResolveDestroyBattlePartner, 0, 0, 0, 0 },
    { 0x1594, Ov002_ResolveApplyPlayerEffect, 0, 0, Ov002_StartDiscardSelfFromHand, 0 },
    { INTERDIMENSIONAL_MATTER_TRANSPORTER, Ov002_ResolveTemporarilyRemoveMonster, 0,
      Ov002_CanActivateReturnRemovedCopy, 0, 0 },
    { 0x15b9, Ov002_ResolveAddDeckChoiceToHand, 0, 0, 0, 0 },
    { APPRENTICE_MAGICIAN, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { 0x1616, Ov002_ResolveReturnGraveChoiceToDeck, 0, 0, 0, Ov002_ChooseGraveTargetByOtherPlayer },
    { GRANADORA, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1642, Ov002_ResolveSummonNamedListChoice, 0, 0, Ov002_StartRequireSpecialSummon, 0 },
    { 0x164f, Ov002_ResolveReviveRecordedMonster, 0, 0, 0, 0 },
    { DESPAIR_FROM_THE_DARK, Ov002_ResolveReviveSelf, 0, 0, 0, 0 },
    { 0x1655, Ov002_ResolveReviveSelf, 0, 0, 0, 0 },
    { BUTTERFLY_DAGGER_ELMA, Ov002_ResolveRecoverSelfFromGrave, 0, 0,
      Ov002_StartOptionalActivation, 0 },
    { DIFFERENT_DIMENSION_GATE, Ov002_ResolveDifferentDimensionGate, 0,
      Ov002_CanActivateDifferentDimensionGate, 0, 0 },
    { 0x1687, Ov002_ResolveShuffleSelfFromGraveIntoDeck, 0, 0, 0, 0 },
    { 0x168f, Ov002_ResolveReviveSingleListedCopy, 0, Ov002_CanActivateOnNamedMonsterSentToGrave,
      Ov002_StartSendSelfFromHand, Ov002_ChooseRecordedCopyInGrave },
    { STRIKE_NINJA, Ov002_ResolveTemporarilyRemoveMonster, 0, Ov002_CanActivateReturnRemovedCopy,
      0, 0 },
    { 0x16be, Ov002_ResolveRestoreRemovedCopyOrBury, 0, Ov002_CanActivateWithUnmarkedCopy,
      Ov002_StartMarkCopy16BE, 0 },
    { GIGANTES, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyAllOtherSpellTraps, 0, 0,
      0 },
    { 0x16c8, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { FUHMA_SHURIKEN, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x16f5, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x16f6, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission,
      Ov002_StartOptionalSummonFromHand, 0 },
    { MANTICORE_OF_DARKNESS, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateManticoreOfDarkness,
      Ov002_StartManticoreOfDarkness, 0 },
    { 0x16fe, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x172f, Ov002_ResolveDealRecordedAttackDamage, 0, 0, 0, 0 },
    { 0x174e, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1774, Ov002_ResolveNegateDestroyAndDraw, 0, Ov002_CanActivateReplyToForcedDiscard,
      Ov002_StartSendSelfFromHand, 0 },
    { 0x1775, Ov002_ResolveRecoverSelfFromGrave, 0, Ov002_CanActivateWithEmptyHand,
      Ov002_StartPayLifePoints, 0 },
    { 0x1793, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1794, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1796, Ov002_ResolveSearchBothDecksToHand, 0, 0, 0, 0 },
    { 0x1799, Ov002_ResolveRecoverStoredGraveCopy, 0, 0, 0, 0 },
    { NIGHT_ASSAILANT, Ov002_ResolveRecoverGraveTargets, 0, 0, 0, Ov002_ChooseListTarget },
    { KING_OF_THE_SWAMP, Ov002_ResolveSearchPolymerization, 0, Ov002_CanActivateKingOfTheSwamp,
      Ov002_StartDiscardSelfFromHand, 0 },
    { CARD_7, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x17c3, Ov002_ResolveSummonHandChoicesInGroup, 0, 0, 0, 0 },
    { 0x17c5, Ov002_ResolveSummonNamedListChoice, 0, 0, Ov002_StartOptionalRemoveSelfFromGrave, 0 },
    { 0x17c9, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSpecialSummonWithFreeZone,
      Ov002_StartOptionalLifePointCost, 0 },
    { WATAPON, Ov002_ResolveSummonSelfFromHand, 0, Ov002_CanActivateSpecialSummonWithFreeZone,
      Ov002_StartOptionalAfterCardChecks, 0 },
    { 0x17d6, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x17de, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateStandbySelfRevival, 0, 0 },
    { 0x17e5, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { MASKED_DRAGON, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { 0x1828, Ov002_ResolveShuffleSelfFromGraveIntoDeck, 0, 0, 0, 0 },
    { 0x1836, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateReviveSelf, 0, 0 },
    { MOKEY_MOKEY_KING, Ov002_ResolveSummonMultipleListChoices, 0, 0,
      Ov002_StartOptionalSpecialSummon, 0 },
    { NECKLACE_OF_COMMAND, Ov002_ResolveNecklaceOfCommand, 0, Ov002_CanActivateNecklaceOfCommand,
      Ov002_StartChooseEffectAndPayCost, 0 },
    { FLINT, Ov002_ResolveEquipSelfFromGrave, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseFlint },
    { SACRED_PHOENIX_OF_NEPHTHYS, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateStandbySelfRevival,
      0, 0 },
    { 0x1867, Ov002_ResolveSummonMoreCopiesFromDeck, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { 0x1869, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x188f, Ov002_ResolveMarkPlayerOrReviveSelf, 0, Ov002_CanActivateBattleLossOrStandbyRevival,
      Ov002_StartOptionalBattleLossPayment, 0 },
    { WINGED_KURIBOH, Ov002_ResolveApplyPlayerEffect, 0, 0, 0, 0 },
    { 0x18b7, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x18bc, Ov002_ResolveRestoreRemovedCopyOrBury, 0, Ov002_CanActivateReturnUnmarkedRemovedSelf,
      Ov002_StartMarkCopy16BE, 0 },
    { KING_OF_THE_SKULL_SERVANTS, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateRemoveFromOwnGrave,
      Ov002_StartKingOfTheSkullServants, 0 },
    { NITRO_UNIT, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { FOREST_GUARD_GREEN_BABOON, Ov002_ResolveForestGuardGreenBaboon, 0, 0,
      Ov002_StartForestGuardGreenBaboon, 0 },
    { UFOROID, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { WROUGHTWEILER, Ov002_ResolveRecoverGraveTargets, 0, 0, 0,
      Ov002_ChooseGraveRecoveryWithPolymerization },
    { 0x190a, Ov002_ResolveSummonOrBranchByStoredType, 0, Ov002_CanActivateSummonWithSameIdInHand,
      Ov002_StartOptionalAfterCardChecks, 0 },
    { 0x1914, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { T_A_D_P_O_L_E, Ov002_ResolveSearchDeckForMoreCopies, 0, Ov002_CanActivateWithCardsInOwnDeck,
      Ov002_StartOptionalActivation, 0 },
    { 0x191a, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawUnlessOpponentBlocks,
      Ov002_StartOptionalActivation, 0 },
    { 0x1939, Ov002_ResolveSummonDeckChoiceByPosition, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { DIVINE_SWORD_PHOENIX_BLADE, Ov002_ResolveRecoverSelfFromGrave, 0,
      Ov002_CanActivateDivineSwordPhoenixBlade, Ov002_StartRemoveChosenGraveCards, 0 },
    { OJAMAGIC, Ov002_ResolveOjamagic, 0, 0, 0, 0 },
    { 0x194a, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOnEnemyAttackAcrossSides, 0, 0 },
    { OXYGEDDON, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOxygeddon, 0, 0 },
    { WATER_DRAGON, Ov002_ResolveReviveEligibleGroupMembers, 0, 0,
      Ov002_StartOptionalAfterCardChecks, Ov002_ChooseWaterDragon },
    { 0x1965, Ov002_ResolveReviveSelf, 0, 0, 0, 0 },
    { 0x1966, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1968, Ov002_ResolveReviveSelfAndReturnHandCards, 0, 0, 0, 0 },
    { 0x1969, Ov002_ResolveReviveSelfThenDestroyTargets, Ov002_FitsSlotDestroyOpposingCardTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseUpToTwoWithSeparatePrompts },
    { 0x196a, Ov002_ResolveAddDeckChoiceToHand, 0, 0, 0, 0 },
    { 0x197d, Ov002_ResolveSummonSelfFromHand, 0, 0, Ov002_StartOptionalAfterCardChecks, 0 },
    { MAGICAL_BLAST, Ov002_ResolveMagicalBlast, 0, 0, Ov002_StartOptionalActivation, 0 },
    { CYCLONE_BOOMERANG, Ov002_ResolveDestroyAndCountForLifeChange,
      Ov002_FitsSlotDestroyAllOtherSpellTraps, 0, 0, 0 },
    { 0x19c5, Ov002_ResolveAddDeckChoiceToHand, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { TREEBORN_FROG, Ov002_ResolveTreebornFrog, 0, Ov002_CanActivateTreebornFrog,
      Ov002_StartOptionalGraveReturnWithMark, 0 },
    { 0x19d2, Ov002_ResolveReviveSelf, 0, 0, 0, 0 },
    { HELIOS_DUO_MEGISTUS, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateReviveSelf, 0, 0 },
    { HELIOS_TRIS_MEGISTUS, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateReviveSelf, 0, 0 },
    { DANDYLION, Ov002_ResolveSummonTokens, 0, 0, Ov002_StartDandylion, 0 },
    { 0x1a02, Ov002_ResolveTemporarilyRemoveMonster, 0, Ov002_CanActivateReturnRemovedCopy, 0, 0 },
    { 0x1a07, Ov002_ResolveDrawCards, 0, 0, Ov002_StartOptionalActivation, 0 },
    { CLOCK_TOWER_PRISON, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateSummonWithZoneAndDeckOrList, 0, 0 },
    { 0x1a24, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartSendSelfAndChosenHandCard, 0 },
    { 0x1a25, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartSendSelfAndChosenHandCard, 0 },
    { 0x1a28, Ov002_ResolveSummonByHandIdAndMarkCopy, 0, 0,
      Ov002_StartOptionalTributeAllOwnMonsters, 0 },
    { WONDER_GARAGE, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x1a60, Ov002_ResolveApplyKindTwoToFittingSlots, Ov002_FitsSlotOwnFaceUpGroupEffect,
      Ov002_CanActivateDuringEnemyBattlePhase, Ov002_StartDiscardSelfFromHand, 0 },
    { DESTINY_HERO_DASHER, Ov002_ResolveDestinyHeroDasher, 0, Ov002_CanActivateWithUnmarkedCopy,
      Ov002_StartDestinyHeroDasher, 0 },
    { 0x1a62, Ov002_ResolveSummonTokens, 0, Ov002_CanActivateReviveSelf,
      Ov002_StartOptionalActivation, 0 },
    { DESTINY_HERO_FEAR_MONGER, Ov002_ResolveReviveGraveTarget, 0,
      Ov002_CanActivateDestinyHeroFearMonger, 0, Ov002_ChooseListTarget },
    { 0x1a7a, Ov002_ResolveTemporarilyRemoveMonster, 0, Ov002_CanActivateReturnRemovedCopy, 0, 0 },
    { SPELL_CALLING, Ov002_ResolveSetSpellFromDeck, 0, Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { 0x1a8e, Ov002_ResolveRecoverStoredGraveCopy, 0, 0, 0, 0 },
    { BABYCERASAURUS, Ov002_ResolveSummonDeckChoiceByPosition, 0,
      Ov002_CanActivateWithCardsInOwnDeck, Ov002_StartRequireSpecialSummon, 0 },
    { 0x1a90, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1a94, Ov002_ResolveAddTwoCountersToFittingSlots, Ov002_FitsSlotFaceUpWithKindFourEffect, 0,
      0, 0 },
    { 0x1a9f, Ov002_ResolveReviveSelf, 0, Ov002_CanActivateReviveSelf, 0, 0 },
    { SEISMIC_SHOCKWAVE, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithListableCard,
      Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { ANCIENT_GEAR_TANK, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b18, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b19, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b25, Ov002_ResolveSummonDeckChoiceByPosition, 0,
      Ov002_CanActivateSummonWithGraveCopyAndDeck, Ov002_StartRemoveSelfFromGrave, 0 },
    { 0x1b2c, Ov002_ResolvePreventDefenderBattleDestruction, 0,
      Ov002_CanActivateGraveReplyToSpecificAttack, Ov002_StartRemoveSelfFromGrave,
      Ov002_ChooseDefendingSlot },
    { 0x1b2d, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b3e, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1b3f, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1b41, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, 0,
      Ov002_StartDiscardSelfFromHand, Ov002_ChooseFieldTarget },
    { 0x1b42, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, 0,
      Ov002_StartDiscardSelfFromHand, Ov002_ChooseFieldTarget },
    { 0x1b43, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, 0,
      Ov002_StartDiscardSelfFromHand, Ov002_ChooseFieldTarget },
    { 0x1b44, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateRemoveFromOpposingGrave,
      Ov002_StartDiscardSelfFromHand, Ov002_ChooseGraveRemovalTargets },
    { 0x1b45, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      0, 0 },
    { 0x1b46, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      0, 0 },
    { 0x1b47, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      0, 0 },
    { 0x1b48, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      0, 0 },
    { 0x1b49, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      0, 0 },
    { 0x1b4a, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      0, 0 },
};
