/* gOv002_Category1EffectRecords: the effects that start by themselves, for a card on the field.
 * Sorted by card number; Ov002_FindEffectRecord searches it. */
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

extern CardFunction Ov002_FitsSlotTrapOrSetDestruction;
extern CardFunction Ov002_FitsSlotDestroyOtherFaceUpLowAtk;
extern CardFunction Ov002_FitsSlotDestroySetSpellTrap;
extern CardFunction Ov002_FitsSlotTargetableMonster;
extern CardFunction Ov002_FitsSlotEctoplasmer;
extern CardFunction Ov002_FitsSlotCyberRaider;
extern CardFunction Ov002_FitsSlotGearfriedTheIronKnight;
extern CardFunction Ov002_FitsSlotOpposingSetDefenceMonster;
extern CardFunction Ov002_FitsSlotOpposingFaceUpLevelFour;
extern CardFunction Ov002_FitsSlotAncientLamp;
extern CardFunction Ov002_FitsSlotTargetOtherSpellTrap;
extern CardFunction Ov002_FitsSlotOwnTargetExceptStoredSlot;
extern CardFunction Ov002_FitsSlotBlindDestruction;
extern CardFunction Ov002_FitsSlotGuardianSphinx;
extern CardFunction Ov002_FitsSlotOpposingSetSpellTrap;
extern CardFunction Ov002_FitsSlotTheLastWarriorFromAnotherPlanet;
extern CardFunction Ov002_FitsSlotOtherFaceUpMonster;
extern CardFunction Ov002_FitsSlotOpposingFaceUpNonTokenTarget;
extern CardFunction Ov002_FitsSlotFaceUpTargetWithDifferentId;
extern CardFunction Ov002_FitsSlotBattleDamageEventMonster;
extern CardFunction Ov002_FitsSlotDestroySpellTrapTarget;
extern CardFunction Ov002_FitsSlotTakeControlByAttribute;
extern CardFunction Ov002_FitsSlotSetCard;
extern CardFunction Ov002_FitsSlotSpellCounterCapacity;
extern CardFunction Ov002_FitsSlotDarkScorpionChickTheYellow;
extern CardFunction Ov002_FitsSlotDestroyFaceUpSpell;
extern CardFunction Ov002_StartOptionalSelfTribute;
extern CardFunction Ov002_StartOptionalPay2000;
extern CardFunction Ov002_StartOptionalPaymentExceptStandby;
extern CardFunction Ov002_StartRequireSameFaceUpCard;
extern CardFunction Ov002_StartJigenBakudan;
extern CardFunction Ov002_StartRemoveThreeFromDeckTop;
extern CardFunction Ov002_StartChooseTwoRandomHandCards;
extern CardFunction Ov002_StartSpiritReturnOrEffect;
extern CardFunction Ov002_StartDarkRoomOfNightmare;
extern CardFunction Ov002_StartOptionalHandSummonExceptDamage;
extern CardFunction Ov002_StartOptionalShowHandCardAndReturn;
extern CardFunction Ov002_StartHeartOfTheUnderdog;
extern CardFunction Ov002_StartDarkMagicianOfChaos;
extern CardFunction Ov002_StartSkullDescoveryKnight;
extern CardFunction Ov002_StartSendSarcophagusSet;
extern CardFunction Ov002_StartLevelUpAtStandbyOrEndPhase;
extern CardFunction Ov002_StartSilentMagicianLV4;
extern CardFunction Ov002_StartOptionalRemoveGraveSelection;
extern CardFunction Ov002_StartConsumePlayerEffectValue;
extern CardFunction Ov002_StartOptionalExtraAttackOnBattleDamage;
extern CardFunction Ov002_StartMarkSelfDestroyOrSummon;
extern CardFunction Ov002_StartOptionalGraveSummonAndMarkUse;
extern CardFunction Ov002_StartNeosFusionReturn;
extern CardFunction Ov002_CanActivateStandbyTributeForTwoTargets;
extern CardFunction Ov002_CanActivateWithOpposingZoneOrStandby;
extern CardFunction Ov002_CanActivateOutsideBattlePhase;
extern CardFunction Ov002_CanActivateJigenBakudan;
extern CardFunction Ov002_CanActivateDefenceBattleOrTurnMark;
extern CardFunction Ov002_CanActivateInspection;
extern CardFunction Ov002_CanActivateEquipLinkOrDefenceBattle;
extern CardFunction Ov002_CanActivateTheEyeOfTruth;
extern CardFunction Ov002_CanActivateSliferTheSkyDragon;
extern CardFunction Ov002_CanActivateTheWingedDragonOfRa;
extern CardFunction Ov002_CanActivateKingTigerWanghu;
extern CardFunction Ov002_CanActivateKineticSoldier;
extern CardFunction Ov002_CanActivateFairyBox;
extern CardFunction Ov002_CanActivateInAttackPosition;
extern CardFunction Ov002_CanActivateInDefencePosition;
extern CardFunction Ov002_CanActivateDestinyBoard;
extern CardFunction Ov002_CanActivateWhileSameEquipAttached;
extern CardFunction Ov002_CanActivateLifeAbsorbingMachine;
extern CardFunction Ov002_CanActivateBattleAgainstStoredType;
extern CardFunction Ov002_CanActivateSpiritReturnOrEffect;
extern CardFunction Ov002_CanActivateSpiritsInvitation;
extern CardFunction Ov002_CanActivateAttackedFaceDownDefender;
extern CardFunction Ov002_CanActivateMirageOfNightmare;
extern CardFunction Ov002_CanActivateSummonTwoFromList;
extern CardFunction Ov002_CanActivateGravekeepersAssailant;
extern CardFunction Ov002_CanActivateFaceUpAttackEnemyToGrave;
extern CardFunction Ov002_CanActivateDamageOrHandSummon;
extern CardFunction Ov002_CanActivateOnOpposingBattleLoss;
extern CardFunction Ov002_CanActivateShinatoKingOfAHigherPlane;
extern CardFunction Ov002_CanActivateWithListableHandEntry;
extern CardFunction Ov002_CanActivateOpposingMonsterToGrave;
extern CardFunction Ov002_CanActivateOnOpposingBattleDestruction;
extern CardFunction Ov002_CanActivateOnInsectBattleLoss;
extern CardFunction Ov002_CanActivateAgainstHighDefence;
extern CardFunction Ov002_CanActivateSkullDescoveryKnight;
extern CardFunction Ov002_CanActivateBattleGraveWithEnemyHand;
extern CardFunction Ov002_CanActivateSummonAfterEnemyGraveEvent;
extern CardFunction Ov002_CanActivateTheFirstSarcophagus;
extern CardFunction Ov002_CanActivateHumanWaveTactics;
extern CardFunction Ov002_CanActivateWithNormalOrFlipSummonMark;
extern CardFunction Ov002_CanActivateDefenceBattleLossToGrave;
extern CardFunction Ov002_CanActivateLevelUpOrDraw;
extern CardFunction Ov002_CanActivateLevelUpOrHitSetDefender;
extern CardFunction Ov002_CanActivateExtraAttackWithWind;
extern CardFunction Ov002_CanActivateOjamaKing;
extern CardFunction Ov002_CanActivateLevelUpWithSlotFlagsClear;
extern CardFunction Ov002_CanActivateSilentSwordsmanLV5;
extern CardFunction Ov002_CanActivateSilentMagicianLV4;
extern CardFunction Ov002_CanActivateOnSummonWithListMinimum;
extern CardFunction Ov002_CanActivateHandSummonWithOneOrFewer;
extern CardFunction Ov002_CanActivateElementalHeroBubbleman;
extern CardFunction Ov002_CanActivateEndPhaseWithHand;
extern CardFunction Ov002_CanActivateDesFrog;
extern CardFunction Ov002_CanActivateOnNonDirectAttack;
extern CardFunction Ov002_CanActivateAgainstLowLevelDefender;
extern CardFunction Ov002_CanActivateEndPhaseGraveRemoval;
extern CardFunction Ov002_CanActivateBattleByAttributeMask;
extern CardFunction Ov002_CanActivateSummonOrMarkedBattleEffect;
extern CardFunction Ov002_CanActivateElementalHeroErikshieler;
extern CardFunction Ov002_CanActivateEndPhaseWithSlotEffect;
extern CardFunction Ov002_CanActivateWithSlotCounter;
extern CardFunction Ov002_CanActivateWithCurrentTurnSlotEffect;
extern CardFunction Ov002_CanActivateNeosFusionReturn;
extern CardFunction Ov002_CanActivateExtraAttackWithSlotMark;
extern CardFunction Ov002_CanActivateSummonStoredGraveCopy;
extern CardFunction Ov002_CanActivateCyberdarkKeel;
extern CardFunction Ov002_CanActivateAgainstOtherCombatant;
extern CardFunction Ov002_CanActivateSendSelfWithCapture;
extern CardFunction Ov002_ResolveDestroyJarAndTurnDragons;
extern CardFunction Ov002_ResolveCastleOfDarkIllusions;
extern CardFunction Ov002_ResolveShuffleOwnDeck;
extern CardFunction Ov002_ResolveRemoveBothBattleMonsters;
extern CardFunction Ov002_ResolveDestroyUpToTwoTargets;
extern CardFunction Ov002_ResolveReturnHandChoicesToDeck;
extern CardFunction Ov002_ResolveTheBistroButcher;
extern CardFunction Ov002_ResolveChangeSidesOrLifePoints;
extern CardFunction Ov002_ResolveDestroySwordsAndGrantEffect;
extern CardFunction Ov002_ResolveMorphingJar;
extern CardFunction Ov002_ResolveReturnChosenSlotsToHand;
extern CardFunction Ov002_ResolveHirosShadowScout;
extern CardFunction Ov002_ResolveSetLastTurnOfHalvedStats;
extern CardFunction Ov002_ResolveSwapControlWithTarget;
extern CardFunction Ov002_ResolveJigenBakudan;
extern CardFunction Ov002_ResolveAttachOrDestroyEquippedMonster;
extern CardFunction Ov002_ResolveCyberRaider;
extern CardFunction Ov002_ResolveLittleWinguard;
extern CardFunction Ov002_ResolveDrillBug;
extern CardFunction Ov002_ResolveChangeTargetPosition;
extern CardFunction Ov002_ResolveTurnSelfToDefence;
extern CardFunction Ov002_ResolveCopycat;
extern CardFunction Ov002_ResolveEctoplasmer;
extern CardFunction Ov002_ResolveReturnAttackerToHand;
extern CardFunction Ov002_ResolveCyberJar;
extern CardFunction Ov002_ResolveForcedRequisition;
extern CardFunction Ov002_ResolveInspection;
extern CardFunction Ov002_ResolveMorphingJar2;
extern CardFunction Ov002_ResolveDestroyOnActivationRecheck;
extern CardFunction Ov002_ResolveTheWingedDragonOfRa;
extern CardFunction Ov002_ResolveSlateWarrior;
extern CardFunction Ov002_ResolveMucusYolk;
extern CardFunction Ov002_ResolveRigrasLeever;
extern CardFunction Ov002_ResolveRocketWarrior;
extern CardFunction Ov002_ResolveRevealAndTestEffectMonster;
extern CardFunction Ov002_ResolveRecheckLifePointEffect;
extern CardFunction Ov002_ResolveGilasaurus;
extern CardFunction Ov002_ResolveReturnRemainingPairToHand;
extern CardFunction Ov002_ResolveBlindDestruction;
extern CardFunction Ov002_ResolveLifeAbsorbingMachine;
extern CardFunction Ov002_ResolveMarkPlayerThenSearchDeck;
extern CardFunction Ov002_ResolveReturnPairToDeckAndHand;
extern CardFunction Ov002_ResolveSelfBattleEffectAtDamageCalc;
extern CardFunction Ov002_ResolveFiberJar;
extern CardFunction Ov002_ResolveSpiritReturnOrEffect;
extern CardFunction Ov002_ResolveOminousFortunetelling;
extern CardFunction Ov002_ResolveSpiritsInvitation;
extern CardFunction Ov002_ResolveGuardianSphinx;
extern CardFunction Ov002_ResolveDiceDuelDamage;
extern CardFunction Ov002_ResolveDonZaloog;
extern CardFunction Ov002_ResolveMirageOfNightmare;
extern CardFunction Ov002_ResolveNeedleWall;
extern CardFunction Ov002_ResolveReturnOpponentGraveCopyToDeck;
extern CardFunction Ov002_ResolveChooseDeckTopOrHand;
extern CardFunction Ov002_ResolveMillOneOpponentCard;
extern CardFunction Ov002_ResolveDiscardOrSummonFromHand;
extern CardFunction Ov002_ResolveApplyPlayerEffectWithCopy;
extern CardFunction Ov002_ResolveRemoveChosenGraveCopies;
extern CardFunction Ov002_ResolveAddCountersToFittingSlots;
extern CardFunction Ov002_ResolveCliffTheTrapRemover;
extern CardFunction Ov002_ResolveApprenticeMagician;
extern CardFunction Ov002_ResolveExcavateDeckForSpellTrap;
extern CardFunction Ov002_ResolveSenriEye;
extern CardFunction Ov002_ResolveRemoveActiveSelfFromPlay;
extern CardFunction Ov002_ResolveEquipGraveTargetToSelf;
extern CardFunction Ov002_ResolveDarkScorpionChickTheYellow;
extern CardFunction Ov002_ResolveDarkScorpionGorgTheStrong;
extern CardFunction Ov002_ResolveDarkScorpionMeanaeTheThorn;
extern CardFunction Ov002_ResolveSasukeSamurai3;
extern CardFunction Ov002_ResolveStumbling;
extern CardFunction Ov002_ResolveTowerOfBabel;
extern CardFunction Ov002_ResolveAddUncappedSelfCounter;
extern CardFunction Ov002_ResolveReturnOrTurnMarkedSlot;
extern CardFunction Ov002_ResolveDestroyMarkedSlot;
extern CardFunction Ov002_ResolveApplyDieRollTimes200;
extern CardFunction Ov002_ResolveDangerousMachineTYPE6;
extern CardFunction Ov002_ResolveDestroyDefenderWithFlagOverride;
extern CardFunction Ov002_ResolveWeaponChange;
extern CardFunction Ov002_ResolveDiscardWithPandemonium;
extern CardFunction Ov002_ResolveSkullDescoveryKnight;
extern CardFunction Ov002_ResolveShuffleRandomHandCardIntoDeck;
extern CardFunction Ov002_ResolveReviveEventCopyInFaceUpDefence;
extern CardFunction Ov002_ResolveTheFirstSarcophagus;
extern CardFunction Ov002_ResolveHumanWaveTactics;
extern CardFunction Ov002_ResolveSummonFromListOrDraw;
extern CardFunction Ov002_ResolveLevelUpOrDestroyDefender;
extern CardFunction Ov002_ResolveGreed;
extern CardFunction Ov002_ResolveSilentMagicianLV4;
extern CardFunction Ov002_ResolveMysticSwordsmanLV6;
extern CardFunction Ov002_ResolveSasukeSamurai4;
extern CardFunction Ov002_ResolveThestalosTheFirestormMonarch;
extern CardFunction Ov002_ResolveDestroySameSourceCopy;
extern CardFunction Ov002_ResolveRemoveOneSelfCounter;
extern CardFunction Ov002_ResolveDrawPlusFaceUpCopies;
extern CardFunction Ov002_ResolveTurnBattlePartnerToDefence;
extern CardFunction Ov002_ResolveEquipAndTakeControlOrChangeLife;
extern CardFunction Ov002_ResolveSendHandCardsBySideFlags;
extern CardFunction Ov002_ResolveSwapSelectedControl;
extern CardFunction Ov002_ResolveLinkAndTakeControl;
extern CardFunction Ov002_ResolveDestroySelfOrDraw;
extern CardFunction Ov002_ResolveDesFrog;
extern CardFunction Ov002_ResolveEquipListChoiceToSelectedSlot;
extern CardFunction Ov002_ResolveChangeBattleDefenderPosition;
extern CardFunction Ov002_ResolveDiscardOneOwnCard;
extern CardFunction Ov002_ResolveWhiteHornsD;
extern CardFunction Ov002_ResolveLoseCounterOnCoinResult;
extern CardFunction Ov002_ResolveGiveControlOrRemoveGraveCards;
extern CardFunction Ov002_ResolvePickAttributesOrDestroyDefender;
extern CardFunction Ov002_ResolveMillOpponentIfActive;
extern CardFunction Ov002_ResolveChooseEffectByGraveCount;
extern CardFunction Ov002_ResolveElementalHeroErikshieler;
extern CardFunction Ov002_ResolveChangeLifePointsIfActive;
extern CardFunction Ov002_ResolveDestroyThenReviveOnOpposingField;
extern CardFunction Ov002_ResolveDestinyHeroDreadmaster;
extern CardFunction Ov002_ResolveMarkSelfDestroyOrSummon;
extern CardFunction Ov002_ResolveDivideCounterOrMarkSelf;
extern CardFunction Ov002_ResolveSendSelfToGraveOrDraw;
extern CardFunction Ov002_ResolveDrawIfActive;
extern CardFunction Ov002_ResolveChimeratechOverdragon;
extern CardFunction Ov002_ResolveSummonHandCopyOrRevealHand;
extern CardFunction Ov002_ResolveRecoverLocatedGraveCopy;
extern CardFunction Ov002_ResolveDrawAfterActivationRecheck;
extern CardFunction Ov002_ResolveHalveOpponentLifeRoundedUp;
extern CardFunction Ov002_ResolveReturnActiveSelfToDeck;
extern CardFunction Ov002_ResolveRemoveSelfKeepingEffects;
extern CardFunction Ov002_ResolveElementalHeroAirman;
extern CardFunction Ov002_ResolveAddSelfCounterByEffect;
extern CardFunction Ov002_ResolveReviveRecordedMonsterWithEffect;
extern CardFunction Ov002_ResolveCyberdarkKeel;
extern CardFunction Ov002_ResolveAncientGearFist;
extern CardFunction Ov002_ResolveSetOrCopyAttackerStats;
extern CardFunction Ov002_ResolveLightLaser;
extern CardFunction Ov002_ChoosePenguinSoldier;
extern CardFunction Ov002_ChooseFieldTargetIfSourcePresent;
extern CardFunction Ov002_ChooseFieldTargetForOptionOne;
extern CardFunction Ov002_ChooseTwoReturnToHandTargets;
extern CardFunction Ov002_ChooseOptionalSecondFieldTarget;
extern CardFunction Ov002_ChooseMonsterTypeOutsideDamageCalc;
extern CardFunction Ov002_ChooseSpiritFieldTarget;
extern CardFunction Ov002_ChooseTwoOpposingAndOneOwn;
extern CardFunction Ov002_ChooseOptionalListTarget;
extern CardFunction Ov002_ChooseOptionalDistinctTargets;
extern CardFunction Ov002_ChooseOjamaKing;
extern CardFunction Ov002_ChooseEquipTargetIfSourcePresent;
extern CardFunction Ov002_ChooseFieldOrSummonListTarget;
extern CardFunction Ov002_ChooseGraveTargetViaOpponent;
extern CardFunction Ov002_ChooseCyberdarkKeel;

const CardEffect gOv002_Category1EffectRecords[477] = {
    { DRAGON_PIPER, Ov002_ResolveDestroyJarAndTurnDragons, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { CASTLE_OF_DARK_ILLUSIONS, Ov002_ResolveCastleOfDarkIllusions, 0,
      Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { REAPER_OF_THE_CARDS, Ov002_ResolveRevealAndTestForDestruction,
      Ov002_FitsSlotTrapOrSetDestruction, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseFieldTarget },
    { CRASS_CLOWN, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { MASK_OF_DARKNESS, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseListTarget },
    { WHITE_MAGICAL_HAT, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { DREAM_CLOWN, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1048, Ov002_ResolveShuffleOwnDeck, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { MYSTERIOUS_PUPPETEER, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { BIG_EYE, Ov002_ResolveReorderDeckTop, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { MASKED_SORCERER, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { TRAP_MASTER, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotTrapOrSetDestruction,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { D_D_WARRIOR, Ov002_ResolveRemoveBothBattleMonsters, 0, 0, 0, 0 },
    { PRINCESS_OF_TSURUGI, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x1147, Ov002_ResolveDestroyUpToTwoTargets, Ov002_FitsSlotDestroyOtherFaceUpLowAtk,
      Ov002_CanActivateStandbyTributeForTwoTargets, Ov002_StartOptionalSelfTribute,
      Ov002_ChooseDistinctFieldTargets },
    { MAGICIAN_OF_FAITH, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseListTarget },
    { 0x1174, Ov002_ResolveGain3000OrLose5000OrBoth, 0, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartCheckSourceAndQueueActivation, 0 },
    { ARMED_NINJA, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotSpellOrSetDestruction,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { AMEBA, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1190, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartOptionalPay2000, 0 },
    { 0x1197, Ov002_ResolveReturnHandChoicesToDeck, 0, 0, 0, 0 },
    { DRAGON_SEEKER, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTargetByRule, 0, 0,
      Ov002_ChooseFieldTarget },
    { MAN_EATER_BUG, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { THE_BISTRO_BUTCHER, Ov002_ResolveTheBistroButcher, 0, 0, 0, 0 },
    { SKELENGEL, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { HANE_HANE, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x11c9, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x11cf, Ov002_ResolveChangeSidesOrLifePoints, 0, Ov002_CanActivateWithOpposingZoneOrStandby,
      Ov002_StartOptionalPaymentExceptStandby, 0 },
    { NEEDLE_WORM, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x11ea, Ov002_ResolveRevealTargetBriefly, Ov002_FitsSlotTargetOpposingSetCard, 0,
      Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { WEATHER_REPORT, Ov002_ResolveDestroySwordsAndGrantEffect, 0,
      Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { GREENKAPPA, Ov002_ResolveDestroySelectedSlots, Ov002_FitsSlotDestroySetSpellTrap,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseDistinctFieldTargets },
    { MORPHING_JAR, Ov002_ResolveMorphingJar, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { PENGUIN_SOLDIER, Ov002_ResolveReturnChosenSlotsToHand, Ov002_FitsSlotMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChoosePenguinSoldier },
    { HIRO_S_SHADOW_SCOUT, Ov002_ResolveHirosShadowScout, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x120e, Ov002_ResolveSetLastTurnOfHalvedStats, 0, 0, 0, 0 },
    { 0x1227, Ov002_ResolveSwapControlWithTarget, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateOutsideBattlePhase, Ov002_StartRequireSameFaceUpCard,
      Ov002_ChooseFieldTarget },
    { 0x1280, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotTargetableMonster,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { JIGEN_BAKUDAN, Ov002_ResolveJigenBakudan, 0, Ov002_CanActivateJigenBakudan,
      Ov002_StartJigenBakudan, 0 },
    { BLAST_SPHERE, Ov002_ResolveAttachOrDestroyEquippedMonster, 0,
      Ov002_CanActivateDefenceBattleOrTurnMark, 0, 0 },
    { INVITATION_TO_A_DARK_SLEEP, Ov002_ResolveLinkTargetToActiveMonster,
      Ov002_FitsSlotTargetableOpposingMonster, 0, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { HANNIBAL_NECROMANCER, Ov002_ResolveAddOneSelfCounter, 0, 0, 0, 0 },
    { BERFOMET, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation, 0 },
    { CYBER_RAIDER, Ov002_ResolveCyberRaider, Ov002_FitsSlotCyberRaider, 0,
      Ov002_StartChooseEffectAndPayCost, Ov002_ChooseFieldTarget },
    { REFLECT_BOUNDER, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { INSECT_QUEEN, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateWithSourceSlotEffect, 0,
      0 },
    { PARASITE_PARACIDE, Ov002_ResolveParasiteParacide, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { LITTLE_WINGUARD, Ov002_ResolveLittleWinguard, 0, 0, Ov002_StartOptionalActivation, 0 },
    { DRILL_BUG, Ov002_ResolveDrillBug, 0, Ov002_CanActivateWithListableCard,
      Ov002_StartOptionalActivation, 0 },
    { 0x12a9, Ov002_ResolveChangeTargetPosition, Ov002_FitsSlotFaceUpMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { SATELLITE_CANNON, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { THE_LAST_WARRIOR_FROM_ANOTHER_PLANET, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotTheLastWarriorFromAnotherPlanet, 0, 0, 0 },
    { 0x12b4, Ov002_ResolveTurnSelfToDefence, 0, 0, 0, 0 },
    { COPYCAT, Ov002_ResolveCopycat, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { ECTOPLASMER, Ov002_ResolveEctoplasmer, Ov002_FitsSlotEctoplasmer, 0, 0, 0 },
    { ROBBIN_GOBLIN, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x130f, Ov002_ResolveRevealHiddenCards, Ov002_FitsSlotSetCard,
      Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { WALL_OF_ILLUSION, Ov002_ResolveReturnAttackerToHand, 0, 0, 0, 0 },
    { SNATCH_STEAL, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { CYBER_JAR, Ov002_ResolveCyberJar, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1334, Ov002_ResolveAddDeckChoiceToHand, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x133b, Ov002_ResolveReviveBothOnOffFieldTrigger, 0, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartCheckSourceAndQueueActivation, 0 },
    { 0x1341, Ov002_ResolveAddDeckChoiceToHand, 0, 0, Ov002_StartOptionalActivation, 0 },
    { APPROPRIATE, Ov002_ResolveDrawCards, 0, Ov002_CanActivateAppropriate, 0, 0 },
    { FORCED_REQUISITION, Ov002_ResolveForcedRequisition, 0, 0, 0, 0 },
    { MINOR_GOBLIN_OFFICIAL, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { INSPECTION, Ov002_ResolveInspection, 0, Ov002_CanActivateInspection,
      Ov002_StartPayLifePoints, 0 },
    { MORPHING_JAR_2, Ov002_ResolveMorphingJar2, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x136a, Ov002_ResolveSummonCopiesAfterLifeChange, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x1370, Ov002_ResolveEquipSelfOrChangeLifePoints, 0,
      Ov002_CanActivateEquipLinkOrDefenceBattle, 0, 0 },
    { THE_EYE_OF_TRUTH, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateTheEyeOfTruth, 0, 0 },
    { SLIFER_THE_SKY_DRAGON, Ov002_ResolveDestroyOnActivationRecheck, 0,
      Ov002_CanActivateSliferTheSkyDragon, 0, 0 },
    { THE_WINGED_DRAGON_OF_RA, Ov002_ResolveTheWingedDragonOfRa,
      Ov002_FitsSlotDestroyMonsterTarget, Ov002_CanActivateTheWingedDragonOfRa,
      Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { KING_TIGER_WANGHU, Ov002_ResolveDestroyOnActivationRecheck, 0,
      Ov002_CanActivateKingTigerWanghu, 0, 0 },
    { AIRKNIGHT_PARSHATH, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { KINETIC_SOLDIER, Ov002_ResolveApplySelfBattleEffect, 0, Ov002_CanActivateKineticSoldier, 0,
      0 },
    { JOWLS_OF_DARK_DEMISE, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { SLATE_WARRIOR, Ov002_ResolveSlateWarrior, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { ELECTROMAGNETIC_BAGWORM, Ov002_ResolveChangeTargetControl,
      Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseFieldTarget },
    { TIMEATER, Ov002_ResolveApplyOpposingPlayerEffectByTurn, 0, 0, 0, 0 },
    { MUCUS_YOLK, Ov002_ResolveMucusYolk, 0, 0, 0, 0 },
    { RIGRAS_LEEVER, Ov002_ResolveRigrasLeever, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { MOISTURE_CREATURE, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingSpellTraps,
      0, 0, 0 },
    { 0x13bd, Ov002_ResolveApplyEffectToOpponent, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { GEARFRIED_THE_IRON_KNIGHT, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotGearfriedTheIronKnight, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { ROCKET_WARRIOR, Ov002_ResolveRocketWarrior, 0, 0, 0, 0 },
    { MASK_OF_DISPEL, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWhileSameEquipAttached, 0,
      0 },
    { MASK_OF_THE_ACCURSED, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateWhileSameEquipAttached, 0, 0 },
    { FAIRY_BOX, Ov002_ResolveFairyBox, 0, Ov002_CanActivateFairyBox, 0, 0 },
    { JAM_BREEDING_MACHINE, Ov002_ResolveSummonSingleToken, 0, 0, 0, 0 },
    { CARD_OF_SAFE_RETURN, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawUnlessOpponentBlocks,
      Ov002_StartOptionalActivation, 0 },
    { 0x1412, Ov002_ResolveRevealAndTestEffectMonster, Ov002_FitsSlotOpposingSetDefenceMonster,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x1413, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingFaceUpLevelFour,
      Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { SPRING_OF_REBIRTH, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x143e, Ov002_ResolveFieldSpellAndLifeChanges, 0, 0, Ov002_StartOptionalLifePointCost, 0 },
    { 0x1441, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { 0x144e, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartRemoveThreeFromDeckTop, 0 },
    { 0x144f, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartChooseTwoRandomHandCards, 0 },
    { 0x1450, Ov002_ResolveRecheckLifePointEffect, 0, Ov002_CanActivateInAttackPosition, 0, 0 },
    { DANCING_FAIRY, Ov002_ResolveRecheckLifePointEffect, 0, Ov002_CanActivateInDefencePosition, 0,
      0 },
    { 0x1454, Ov002_ResolveRecheckLifePointEffect, 0, 0, 0, 0 },
    { DESTINY_BOARD, Ov002_ResolveDestinyBoard, 0, Ov002_CanActivateDestinyBoard, 0, 0 },
    { ANCIENT_LAMP, Ov002_ResolveRedirectAttackToStoredTarget, Ov002_FitsSlotAncientLamp,
      Ov002_CanActivateDefenceBattleEvent, Ov002_StartOptionalActivation,
      Ov002_ChooseFieldTarget },
    { MYSTICAL_BEAST_SERKET, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { KYCOO_THE_GHOST_DESTROYER, Ov002_ResolveRemoveGraveTargets, 0,
      Ov002_CanActivateRemoveFromOpposingGrave, Ov002_StartOptionalActivation,
      Ov002_ChooseGraveRemovalTargets },
    { SUMMONER_OF_ILLUSIONS, Ov002_ResolveSummonFusionWithEffectId,
      Ov002_FitsSlotTributeOtherMonster, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1485, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      0, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x1487, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      0, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { GILASAURUS, Ov002_ResolveGilasaurus, 0, 0, 0, 0 },
    { 0x1489, Ov002_ResolveReturnRemainingPairToHand, Ov002_FitsSlotTargetOtherSpellTrap,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseTwoReturnToHandTargets },
    { 0x148a, Ov002_ResolveRedirectAttackToStoredTarget, Ov002_FitsSlotOwnTargetExceptStoredSlot,
      0, 0, Ov002_ChooseFieldTarget },
    { 0x148b, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseMultipleListTargets },
    { BLIND_DESTRUCTION, Ov002_ResolveBlindDestruction, Ov002_FitsSlotBlindDestruction, 0, 0, 0 },
    { VISER_DES, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotTargetableOpposingMonster,
      0, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { NIGHTMARE_WHEEL, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWhileSameEquipAttached,
      0, 0 },
    { BYSER_SHOCK, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotSetCard, 0, 0, 0 },
    { 0x14bb, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { LIFE_ABSORBING_MACHINE, Ov002_ResolveLifeAbsorbingMachine, 0,
      Ov002_CanActivateLifeAbsorbingMachine, 0, 0 },
    { 0x14c4, Ov002_ResolveMarkPlayerThenSearchDeck, 0, Ov002_CanActivateWithCardsInOwnDeck,
      Ov002_StartOptionalActivation, 0 },
    { MARAUDING_CAPTAIN, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x14c9, Ov002_ResolveReturnPairToDeckAndHand, Ov002_FitsSlotFaceUpMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseOptionalSecondFieldTarget },
    { 0x14cc, Ov002_ResolveSelfBattleEffectAtDamageCalc, 0,
      Ov002_CanActivateBattleAgainstStoredType, 0, Ov002_ChooseMonsterTypeOutsideDamageCalc },
    { 0x14cd, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x14ce, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { CESTUS_OF_DAGLA, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x14ef, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseListTarget },
    { 0x14f1, Ov002_ResolveReturnAttackerToHand, 0, 0, 0, 0 },
    { FIBER_JAR, Ov002_ResolveFiberJar, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { GRADIUS_OPTION, Ov002_ResolveLinkTargetToActiveMonster,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0, 0, Ov002_ChooseFieldTarget },
    { 0x14fd, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x14fe, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { YATA_GARASU, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1500, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1501, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1502, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1503, Ov002_ResolveSpiritReturnOrEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateSpiritReturnOrEffect, Ov002_StartSpiritReturnOrEffect,
      Ov002_ChooseSpiritFieldTarget },
    { 0x1504, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { ASURA_PRIEST, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1506, Ov002_ResolveSpiritReturnOrEffect, 0, Ov002_CanActivateSpiritReturnOrEffect, 0, 0 },
    { SMOKE_GRENADE_OF_THE_THIEF, Ov002_ResolveDiscardFromChosenHand, 0, 0, 0,
      Ov002_ChooseOpponent },
    { BLAST_WITH_CHAIN, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestructibleCardTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { OMINOUS_FORTUNETELLING, Ov002_ResolveOminousFortunetelling, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, 0 },
    { SPIRIT_S_INVITATION, Ov002_ResolveSpiritsInvitation, 0, Ov002_CanActivateSpiritsInvitation,
      0, 0 },
    { 0x1520, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { VAMPIRE_LORD, Ov002_ResolveReviveOrSendChosenDeckKind, 0,
      Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { SASUKE_SAMURAI, Ov002_ResolveDestroyBattleDefender, 0,
      Ov002_CanActivateAgainstFaceDownDefender, 0, 0 },
    { 0x1525, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1526, Ov002_ResolveSpiritReturnOrEffect, Ov002_FitsSlotOtherFaceUpMonster,
      Ov002_CanActivateSpiritReturnOrEffect, 0, 0 },
    { 0x1527, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { SWARM_OF_SCARABS, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0,
      0, Ov002_ChooseFieldTarget },
    { SWARM_OF_LOCUSTS, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget,
      0, 0, Ov002_ChooseFieldTarget },
    { 0x152d, Ov002_ResolveApplySelfBattleEffect, 0, Ov002_CanActivateAttackedFaceDownDefender, 0,
      0 },
    { GUARDIAN_SPHINX, Ov002_ResolveGuardianSphinx, Ov002_FitsSlotGuardianSphinx, 0, 0, 0 },
    { 0x1530, Ov002_ResolveDiceDuelDamage, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { DARK_SCORPION_BURGLARS, Ov002_ResolveSendDeckChoiceToGrave, 0,
      Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { DON_ZALOOG, Ov002_ResolveDonZaloog, 0, 0, Ov002_StartOfferEffectModesAndActivate, 0 },
    { 0x1533, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1534, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, 0,
      Ov002_ChooseListTarget },
    { 0x1535, Ov002_ResolveRevealHiddenCards, Ov002_FitsSlotOpposingSetSpellTrap, 0, 0, 0 },
    { MIRAGE_OF_NIGHTMARE, Ov002_ResolveMirageOfNightmare, 0, Ov002_CanActivateMirageOfNightmare,
      0, 0 },
    { ORDEAL_OF_A_TRAVELER, Ov002_ResolveOrdealOfATraveler, 0, Ov002_CanActivateOrdealOfATraveler,
      Ov002_StartOptionalActivation, 0 },
    { BOTTOMLESS_SHIFTING_SAND, Ov002_ResolveDestroyByExtremeStat,
      Ov002_FitsSlotFaceUpMonsterByStoredAttack, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { NEEDLE_WALL, Ov002_ResolveNeedleWall, Ov002_FitsSlotDestroyOpposingMonsters, 0, 0, 0 },
    { GILFORD_THE_LIGHTNING, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotDestroyOpposingMonsters, 0, 0, 0 },
    { 0x154d, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { TOON_MASKED_SORCERER, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { TOON_GEMINI_ELF, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x156a, Ov002_ResolveReviveCompleteMaterialGroup, 0, Ov002_CanActivateSummonTwoFromList,
      Ov002_StartOptionalLifePointCost, Ov002_ChooseMultipleListTargets },
    { COFFIN_SELLER, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { LAVA_GOLEM, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { DARK_JEROID, Ov002_ResolveApplyKindThreeToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1585, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1586, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1587, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x158b, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList,
      Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { GRAVEKEEPERS_ASSAILANT, Ov002_ResolveChangeFittingTargetPosition,
      Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateGravekeepersAssailant,
      Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x158e, Ov002_ResolveRevealTargetBriefly, Ov002_FitsSlotTargetOpposingSetCard, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x158f, Ov002_ResolveReturnOpponentGraveCopyToDeck, 0,
      Ov002_CanActivateEnemyOwnedMonsterToGrave, Ov002_StartOptionalActivation, 0 },
    { A_CAT_OF_ILL_OMEN, Ov002_ResolveChooseDeckTopOrHand, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x1592, Ov002_ResolveReturnOpponentGraveCopyToDeck, 0,
      Ov002_CanActivateFaceUpAttackEnemyToGrave, Ov002_StartOptionalActivation, 0 },
    { 0x1593, Ov002_ResolveChooseDeckTopOrHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1595, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { SPIRIT_REAPER, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x1598, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { DARK_ROOM_OF_NIGHTMARE, Ov002_ResolveLifePointChanges, 0, 0, Ov002_StartDarkRoomOfNightmare,
      0 },
    { 0x15b6, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateSummonWithNamedAlly,
      Ov002_StartOptionalActivation, 0 },
    { 0x15b9, Ov002_ResolveMillOneOpponentCard, 0, 0, 0, 0 },
    { 0x15d0, Ov002_ResolveDiscardOrSummonFromHand, 0, Ov002_CanActivateDamageOrHandSummon,
      Ov002_StartOptionalHandSummonExceptDamage, 0 },
    { 0x15d1, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x15d4, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission,
      Ov002_StartOptionalSummonFromHand, 0 },
    { 0x15d5, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateSpecialSummonWithFreeZone, 0, 0 },
    { 0x15d6, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x15d7, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroySetSpellTrap, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x15d9, Ov002_ResolveApplyPlayerEffectWithCopy, 0, 0, 0, 0 },
    { 0x15dc, Ov002_ResolveDrawThenReturnHandCard, 0, Ov002_CanActivateOnOpposingBattleLoss, 0, 0 },
    { 0x15dd, Ov002_ResolveRemoveChosenGraveCopies, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x15de, Ov002_ResolveDiscardDeclaredNameOrRandom, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseDeclaredCardName },
    { 0x15e0, Ov002_ResolveDestroyBattleDefender, 0, Ov002_CanActivateAgainstFaceDownDefender, 0,
      0 },
    { 0x160e, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOpposingFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { APPRENTICE_MAGICIAN, Ov002_ResolveApprenticeMagician, Ov002_FitsSlotSpellCounterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1613, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { BREAKER_THE_MAGICAL_WARRIOR, Ov002_ResolveAddOneSelfCounter, 0, 0, 0, 0 },
    { 0x1618, Ov002_ResolveAddCountersToFittingSlots, Ov002_FitsSlotSpellCounterCapacity,
      Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { DES_KOALA, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { CLIFF_THE_TRAP_REMOVER, Ov002_ResolveCliffTheTrapRemover,
      Ov002_FitsSlotDestroyOtherSpellTrap, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { 0x161f, Ov002_ResolveExcavateDeckForSpellTrap, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1623, Ov002_ResolveReturnChosenSlotsToHand, Ov002_FitsSlotTargetableMonster,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseTwoOpposingAndOneOwn },
    { SENRI_EYE, Ov002_ResolveSenriEye, 0, Ov002_CanActivateWithCardsInOpposingDeck,
      Ov002_StartOptionalLifePointCost, 0 },
    { BOWGANIAN, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { GRANADORA, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { SHINATO_KING_OF_A_HIGHER_PLANE, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateShinatoKingOfAHigherPlane, 0, 0 },
    { 0x1643, Ov002_ResolveRemoveActiveSelfFromPlay, 0, Ov002_CanActivateWithSourceSlotEffect, 0,
      0 },
    { 0x1644, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { EXODIA_NECROSS, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1647, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x164a, Ov002_ResolveEquipGraveTargetToSelf, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x164d, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { DARK_SCORPION_CHICK_THE_YELLOW, Ov002_ResolveDarkScorpionChickTheYellow,
      Ov002_FitsSlotDarkScorpionChickTheYellow, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { D_D_WARRIOR_LADY, Ov002_ResolveRemoveBothBattleMonsters, 0, 0, Ov002_StartOptionalActivation,
      0 },
    { PRECIOUS_CARDS_FROM_BEYOND, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x167c, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestructibleCardTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { DARK_SCORPION_GORG_THE_STRONG, Ov002_ResolveDarkScorpionGorgTheStrong,
      Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateWithoutSlotCheck,
      Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { DARK_SCORPION_MEANAE_THE_THORN, Ov002_ResolveDarkScorpionMeanaeTheThorn, 0, 0,
      Ov002_StartOfferEffectModesAndActivate, 0 },
    { 0x1689, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x168b, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x1690, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpTargetByCardRule, 0, 0,
      Ov002_ChooseFieldTarget },
    { TSUKUYOMI, Ov002_ResolveSpiritReturnOrEffect, Ov002_FitsSlotTurnMonsterFaceDown,
      Ov002_CanActivateSpiritReturnOrEffect, 0, Ov002_ChooseSpiritFieldTarget },
    { FALLING_DOWN, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { PANDEMONIUM, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithCardsInOwnDeck,
      Ov002_StartOptionalActivation, 0 },
    { 0x16ab, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingCardTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { CRIMSON_NINJA, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotTrapOrSetDestruction,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x16ba, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x16bb, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithCardsInOwnDeck,
      Ov002_StartOptionalActivation, 0 },
    { 0x16bc, Ov002_ResolveEquipGraveTargetToSelf, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { SASUKE_SAMURAI_3, Ov002_ResolveSasukeSamurai3, 0, 0, 0, 0 },
    { 0x16c1, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithListableHandEntry,
      Ov002_StartOptionalShowHandCardAndReturn, 0 },
    { 0x16c2, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseListTarget },
    { INFERNO, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { 0x16c6, Ov002_ResolveSkipOpponentDraw, 0, Ov002_CanActivateOnOpposingBattleDestruction, 0,
      0 },
    { BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, Ov002_ResolveGrantSelfExtraAttack, 0,
      Ov002_CanActivateExtraAttack, Ov002_StartOptionalExtraAttack, 0 },
    { HEART_OF_THE_UNDERDOG, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawUnlessOpponentBlocks,
      Ov002_StartHeartOfTheUnderdog, 0 },
    { STUMBLING, Ov002_ResolveStumbling, 0, 0, 0, 0 },
    { RECYCLE, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard,
      Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { SOUL_ABSORPTION, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { TOWER_OF_BABEL, Ov002_ResolveTowerOfBabel, 0, 0, 0, 0 },
    { 0x16f7, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { DARK_MAGICIAN_OF_CHAOS, Ov002_ResolveRecoverGraveTargets, 0, 0,
      Ov002_StartDarkMagicianOfChaos, Ov002_ChooseListTarget },
    { STEALTH_BIRD, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x16fb, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x16fd, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission,
      Ov002_StartOptionalSummonFromHand, 0 },
    { 0x16fe, Ov002_ResolveAddUncappedSelfCounter, 0, 0, 0, 0 },
    { 0x1700, Ov002_ResolveReturnOrTurnMarkedSlot, 0, 0, 0, 0 },
    { 0x1703, Ov002_ResolveReturnOrTurnMarkedSlot, 0, 0, 0, 0 },
    { 0x1704, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateOnInsectBattleLoss, 0, 0 },
    { 0x170b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { MANJU_OF_THE_TEN_THOUSAND_HANDS, Ov002_ResolveAddDeckChoiceToHand, 0, 0,
      Ov002_StartOptionalActivation, 0 },
    { GETSU_FUHMA, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { RYU_KOKKI, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { BEGONE_KNAVE, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotBattleDamageEventMonster,
      0, 0, 0 },
    { ROBBIN_ZOMBIE, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0,
      0 },
    { 0x172a, Ov002_ResolveSetTargetFaceDownDefence, Ov002_FitsSlotOpposingFaceUpNonTokenTarget,
      Ov002_CanActivateOpposingMonsterToGrave, Ov002_StartOptionalActivation,
      Ov002_ChooseFieldTarget },
    { 0x172b, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { D_D_ASSAILANT, Ov002_ResolveRemoveBothBattleMonsters, 0, 0, 0, 0 },
    { 0x172d, Ov002_ResolveApplyOpposingPlayerEffectByTurn, 0, 0, 0, 0 },
    { 0x1737, Ov002_ResolveApplyDieRollTimes200, 0, 0, 0, 0 },
    { DANGEROUS_MACHINE_TYPE_6, Ov002_ResolveDangerousMachineTYPE6, 0, 0, 0, 0 },
    { 0x1740, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1744, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x1745, Ov002_ResolveEquipGraveTargetToSelf, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x1746, Ov002_ResolveReviveOrSendChosenDeckKind, 0, Ov002_CanActivateWithCardsInOpposingDeck,
      0, 0 },
    { 0x1749, Ov002_ResolveReturnOrTurnMarkedSlot, 0, 0, 0, 0 },
    { 0x174a, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x174b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { ZABORG_THE_THUNDER_MONARCH, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget,
      0, 0, Ov002_ChooseFieldTarget },
    { 0x1752, Ov002_ResolveDestroyDefenderWithFlagOverride, 0, Ov002_CanActivateAgainstHighDefence,
      0, 0 },
    { 0x1756, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { WHITE_MAGICIAN_PIKERU, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { WEAPON_CHANGE, Ov002_ResolveWeaponChange, Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0,
      Ov002_StartOptionalLifePointCost, Ov002_ChooseFieldTarget },
    { BACKFIRE, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x176c, Ov002_ResolveDiscardWithPandemonium, 0, 0, 0, 0 },
    { MARSHMALLON, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { SKULL_DESCOVERY_KNIGHT, Ov002_ResolveSkullDescoveryKnight, 0,
      Ov002_CanActivateSkullDescoveryKnight, Ov002_StartSkullDescoveryKnight, 0 },
    { SPIRIT_OF_THE_PHARAOH, Ov002_ResolveReviveEligibleGroupMembers, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartOptionalActivation,
      Ov002_ChooseMultipleListTargets },
    { 0x178a, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard,
      Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x178c, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard,
      Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x178d, Ov002_ResolveShuffleRandomHandCardIntoDeck, 0,
      Ov002_CanActivateBattleGraveWithEnemyHand, 0, 0 },
    { 0x178e, Ov002_ResolveSetTargetFaceDownDefence, Ov002_FitsSlotFaceUpTargetWithDifferentId,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x1791, Ov002_ResolveReviveEventCopyInFaceUpDefence, 0,
      Ov002_CanActivateSummonAfterEnemyGraveEvent, Ov002_StartOptionalActivation, 0 },
    { 0x1792, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x1795, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      Ov002_ChooseOptionalListTarget },
    { NIGHT_ASSAILANT, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { BLESSINGS_OF_THE_NILE, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { THE_FIRST_SARCOPHAGUS, Ov002_ResolveTheFirstSarcophagus, 0,
      Ov002_CanActivateTheFirstSarcophagus, Ov002_StartSendSarcophagusSet, 0 },
    { HUMAN_WAVE_TACTICS, Ov002_ResolveHumanWaveTactics, 0, Ov002_CanActivateHumanWaveTactics, 0,
      0 },
    { DES_COUNTERBLOW, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotBattleDamageEventMonster, 0,
      0, 0 },
    { LABYRINTH_OF_NIGHTMARE, Ov002_ResolveSwitchFittingPositions, Ov002_FitsSlotFaceUpGroupEffect,
      0, 0, 0 },
    { 0x17bc, Ov002_ResolveRemoveFittingSlotsOrBurySelf, 0,
      Ov002_CanActivateWithNormalOrFlipSummonMark, 0, 0 },
    { 0x17c7, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateDefenceBattleLossToGrave, 0, 0 },
    { 0x17c8, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateDefenceBattleLossToGrave, 0, 0 },
    { 0x17c9, Ov002_ResolveApplyEffectToSelf, 0, 0, Ov002_StartOptionalLifePointCost, 0 },
    { 0x17d1, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear,
      Ov002_StartOptionalLevelUp, 0 },
    { HORUS_THE_BLACK_FLAME_DRAGON_LV4, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { HORUS_THE_BLACK_FLAME_DRAGON_LV6, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { 0x17d5, Ov002_ResolveSummonFromListOrDraw, 0, Ov002_CanActivateLevelUpOrDraw,
      Ov002_StartLevelUpAtStandbyOrEndPhase, 0 },
    { MYSTIC_SWORDSMAN_LV2, Ov002_ResolveLevelUpOrDestroyDefender, 0,
      Ov002_CanActivateLevelUpOrHitSetDefender, Ov002_StartLevelUpAtStandbyOrEndPhase, 0 },
    { MYSTIC_SWORDSMAN_LV4, Ov002_ResolveLevelUpOrDestroyDefender, 0,
      Ov002_CanActivateLevelUpOrHitSetDefender, Ov002_StartLevelUpAtStandbyOrEndPhase, 0 },
    { ARMED_DRAGON_LV3, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSendSelfToLevelUp,
      Ov002_StartOptionalLevelUp, 0 },
    { ARMED_DRAGON_LV5, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { NINJA_GRANDMASTER_SASUKE, Ov002_ResolveDestroyBattleDefender, 0,
      Ov002_CanActivateAgainstFaceUpDefender, 0, 0 },
    { 0x17e0, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { MOBIUS_THE_FROST_MONARCH, Ov002_ResolveDestroySelectedSlots,
      Ov002_FitsSlotDestroyOtherSpellTrap, 0, Ov002_StartOptionalActivation,
      Ov002_ChooseOptionalDistinctTargets },
    { ELEMENT_DRAGON, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithWind,
      Ov002_StartOptionalExtraAttack, 0 },
    { 0x17ea, Ov002_ResolveDestroySelectedSlots, Ov002_FitsSlotDestroyMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseDistinctFieldTargets },
    { 0x17ec, Ov002_ResolveReturnChosenSlotsToHand, Ov002_FitsSlotMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseOptionalDistinctTargets },
    { OJAMA_KING, Ov002_ResolveBlockSelectedZones, 0, Ov002_CanActivateOjamaKing, 0,
      Ov002_ChooseOjamaKing },
    { TWO_MAN_CELL_BATTLE, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { GREED, Ov002_ResolveGreed, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { GREEN_GADGET, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation,
      0 },
    { RED_GADGET, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation,
      0 },
    { YELLOW_GADGET, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation,
      0 },
    { SILENT_SWORDSMAN_LV3, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateLevelUpWithSlotFlagsClear, Ov002_StartOptionalLevelUp, 0 },
    { SILENT_SWORDSMAN_LV5, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateSilentSwordsmanLV5, Ov002_StartOptionalLevelUp, 0 },
    { SILENT_MAGICIAN_LV4, Ov002_ResolveSilentMagicianLV4, 0, Ov002_CanActivateSilentMagicianLV4,
      Ov002_StartSilentMagicianLV4, 0 },
    { 0x1822, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear,
      Ov002_StartOptionalLevelUp, 0 },
    { MYSTIC_SWORDSMAN_LV6, Ov002_ResolveMysticSwordsmanLV6, 0,
      Ov002_CanActivateAgainstFaceDownDefender, 0, 0 },
    { 0x1826, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithWind,
      Ov002_StartOptionalExtraAttack, 0 },
    { SASUKE_SAMURAI_4, Ov002_ResolveSasukeSamurai4, 0, 0, 0, 0 },
    { RAGING_FLAME_SPRITE, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { THESTALOS_THE_FIRESTORM_MONARCH, Ov002_ResolveThestalosTheFirestormMonarch, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, 0 },
    { 0x1835, Ov002_ResolveDestroySameSourceCopy, 0, 0, 0, 0 },
    { 0x1837, Ov002_ResolveRemoveOneSelfCounter, 0, 0, 0, 0 },
    { 0x1839, Ov002_ResolveDrawPlusFaceUpCopies, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x183c, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateRemoveFromOpposingGrave,
      Ov002_StartOptionalActivation, Ov002_ChooseGraveRemovalTargets },
    { HARPIES_HUNTING_GROUND, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroySpellTrapTarget, 0,
      0, Ov002_ChooseFieldTarget },
    { SACRED_PHOENIX_OF_NEPHTHYS, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotDestroyAllOtherSpellTraps, 0, 0, 0 },
    { 0x185e, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear,
      Ov002_StartOptionalLevelUp, 0 },
    { GRANMARG_THE_ROCK_MONARCH, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSetCard, 0,
      0, Ov002_ChooseFieldTarget },
    { 0x1861, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithWind,
      Ov002_StartOptionalExtraAttack, 0 },
    { MAJI_GIRE_PANDA, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1864, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateOnSummonWithListMinimum,
      Ov002_StartOptionalActivation, Ov002_ChooseMultipleListTargets },
    { 0x1866, Ov002_ResolveTurnBattlePartnerToDefence, 0, 0, 0, 0 },
    { 0x1868, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x186b, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x186e, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1875, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1877, Ov002_ResolveEquipAndTakeControlOrChangeLife, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseEquipTargetIfSourcePresent },
    { POISON_FANGS, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { SPIRAL_SPEAR_STRIKE, Ov002_ResolveDrawThenDiscard, 0, 0, 0, 0 },
    { CENTRIFUGAL_FIELD, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateWithListableCard, 0,
      Ov002_ChooseListTarget },
    { 0x1891, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x189e, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateHandSummonWithOneOrFewer,
      Ov002_StartOptionalSummonFromHand, 0 },
    { 0x189f, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x18ae, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateEnemyOwnedMonsterToGrave, 0,
      0 },
    { 0x18b2, Ov002_ResolveSendHandCardsBySideFlags, 0, 0, 0, 0 },
    { 0x18b5, Ov002_ResolveSwapSelectedControl, Ov002_FitsSlotExchangeControl,
      Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x18b6, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x18ba, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x18bb, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x18be, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyDefenceMonster,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x18bf, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c0, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c1, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c2, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { ELEMENTAL_HERO_FLAME_WINGMAN, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x18d0, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { KOZAKY_S_SELF_DESTRUCT_BUTTON, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x18e0, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOtherSpellTrap,
      Ov002_CanActivateRemoveFromOwnGrave, Ov002_StartOptionalRemoveGraveSelection, 0 },
    { 0x18e6, Ov002_ResolveApplyPlayerEffectWithCopy, 0, 0, 0, 0 },
    { DRILLROID, Ov002_ResolveDestroyDefenderWithFlagOverride, 0,
      Ov002_CanActivateAgainstFaceUpDefender, 0, 0 },
    { 0x18f8, Ov002_ResolveAddUncappedSelfCounter, 0, Ov002_CanActivateInDefencePosition, 0, 0 },
    { ELEMENTAL_HERO_BUBBLEMAN, Ov002_ResolveDrawCards, 0, Ov002_CanActivateElementalHeroBubbleman,
      Ov002_StartOptionalActivation, 0 },
    { 0x1900, Ov002_ResolveTurnSelfToDefence, 0, 0, 0, 0 },
    { 0x190a, Ov002_ResolveSummonOrBranchByStoredType, Ov002_FitsSlotDestroyOpposingCardTarget,
      Ov002_CanActivateWithoutSlotCheck, Ov002_StartConsumePlayerEffectValue,
      Ov002_ChooseFieldOrSummonListTarget },
    { 0x1911, Ov002_ResolveDestroySelfOrDraw, 0, Ov002_CanActivateEndPhaseWithHand, 0, 0 },
    { 0x1913, Ov002_ResolveRemoveOneSelfCounter, 0, 0, 0, 0 },
    { DES_FROG, Ov002_ResolveDesFrog, 0, Ov002_CanActivateDesFrog, Ov002_StartOptionalActivation,
      0 },
    { EBON_MAGICIAN_CURRAN, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { PREPARE_TO_STRIKE_BACK, Ov002_ResolvePrepareToStrikeBack, 0,
      Ov002_CanActivateOnAttackOfFaceUpDefender, 0, 0 },
    { 0x1938, Ov002_ResolveEquipListChoiceToSelectedSlot, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, 0 },
    { 0x193b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { ELEMENTAL_HERO_SHINING_FLARE_WINGMAN, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { HYDROGEDDON, Ov002_ResolveSummonDeckChoiceByPosition, 0,
      Ov002_CanActivateOpposingMonsterToGrave, Ov002_StartOptionalSpecialSummon, 0 },
    { 0x1954, Ov002_ResolveChangeBattleDefenderPosition, 0, Ov002_CanActivateOnNonDirectAttack,
      Ov002_StartOptionalActivation, Ov002_ChooseStoreDefenderCopy },
    { 0x1962, Ov002_ResolveRemoveOneSelfCounter, 0, 0, 0, 0 },
    { 0x1963, Ov002_ResolveDestroyBattleDefender, 0, Ov002_CanActivateAgainstLowLevelDefender, 0,
      0 },
    { 0x1967, Ov002_ResolveDiscardOneOwnCard, 0, Ov002_CanActivateWithOtherHandCard,
      Ov002_StartOptionalActivation, 0 },
    { 0x1971, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList,
      Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x1972, Ov002_ResolveSummonFilteredDeckChoice, 0, Ov002_CanActivatePlayOrSummonWithSlotMark,
      Ov002_StartOptionalActivation, 0 },
    { ARMED_CHANGER, Ov002_ResolveRecoverGraveTargets, 0, 0, Ov002_StartOptionalAfterCardChecks,
      Ov002_ChooseListTarget },
    { 0x197d, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction,
      Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseAttribute },
    { ELEMENTAL_HERO_STEAM_HEALER, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { WHITE_HORNS_D, Ov002_ResolveWhiteHornsD, 0, Ov002_CanActivateRemoveFromOpposingGrave, 0,
      Ov002_ChooseGraveRemovalTargets },
    { HAMON_LORD_OF_STRIKING_THUNDER, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { RAVIEL_LORD_OF_PHANTASMS, Ov002_ResolveSummonSingleToken, 0,
      Ov002_CanActivateSpecialSummonWithFreeZone, 0, 0 },
    { ELEMENTAL_HERO_NEO_BUBBLEMAN, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { 0x19a7, Ov002_ResolveSummonMoreCopiesFromDeck, 0, Ov002_CanActivateSummonWithNonemptyDeck,
      Ov002_StartOptionalActivation, 0 },
    { ADHESIVE_EXPLOSIVE, Ov002_ResolveAttachOrDestroyEquippedMonster, 0,
      Ov002_CanActivateDefenceBattleOrTurnMark, 0, 0 },
    { 0x19bf, Ov002_ResolveLoseCounterOnCoinResult, 0, 0, 0, 0 },
    { 0x19c0, Ov002_ResolveGiveControlOrRemoveGraveCards, 0, Ov002_CanActivateEndPhaseGraveRemoval,
      0, Ov002_ChooseGraveTargetViaOpponent },
    { 0x19c2, Ov002_ResolvePickAttributesOrDestroyDefender, 0,
      Ov002_CanActivateBattleByAttributeMask, 0, 0 },
    { 0x19c6, Ov002_ResolveTurnSelfToDefence, 0, 0, 0, 0 },
    { 0x19c7, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x19ca, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x19cd, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x19ce, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x19cf, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x19d0, Ov002_ResolveMillOpponentIfActive, 0, 0, 0, 0 },
    { 0x19d3, Ov002_ResolveChooseEffectByGraveCount, 0,
      Ov002_CanActivateSummonOrMarkedBattleEffect, Ov002_StartOptionalExtraAttackOnBattleDamage,
      0 },
    { RUIN_QUEEN_OF_OBLIVION, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttack,
      Ov002_StartOptionalExtraAttack, 0 },
    { ELEMENTAL_HERO_ERIKSHIELER, Ov002_ResolveElementalHeroErikshieler, 0,
      Ov002_CanActivateElementalHeroErikshieler, 0, 0 },
    { 0x19f0, Ov002_ResolveChangeLifePointsIfActive, 0, 0, 0, 0 },
    { 0x19f1, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpTargetByCardRule, 0,
      Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x19f4, Ov002_ResolveDestroyThenReviveOnOpposingField,
      Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { DESTINY_HERO_CAPTAIN_TENACIOUS, Ov002_ResolveReviveGraveTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartOptionalActivation,
      Ov002_ChooseListTarget },
    { DESTINY_HERO_DREADMASTER, Ov002_ResolveDestinyHeroDreadmaster, 0, 0, 0, 0 },
    { 0x1a0a, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyFaceUpSpell, 0, 0, 0 },
    { CLOCK_TOWER_PRISON, Ov002_ResolveAddUncappedSelfCounter, 0, 0, 0, 0 },
    { 0x1a1b, Ov002_ResolveApplyOpponentEffectWithValue, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x1a1c, Ov002_ResolveMarkSelfDestroyOrSummon, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap,
      Ov002_CanActivateOnOpposingBattleDestruction, Ov002_StartMarkSelfDestroyOrSummon,
      Ov002_ChooseFieldTargetForOptionTwo },
    { 0x1a1d, Ov002_ResolveDivideCounterOrMarkSelf, 0, Ov002_CanActivateWithSlotCounter, 0, 0 },
    { 0x1a1f, Ov002_ResolveSendSelfToGraveOrDraw, 0, Ov002_CanActivateEndPhaseWithSlotEffect, 0,
      0 },
    { 0x1a20, Ov002_ResolveSendActiveSelfToGrave, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1a21, Ov002_ResolveSendActiveSelfToGrave, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1a22, Ov002_ResolveDrawIfActive, 0, 0, 0, 0 },
    { 0x1a23, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x1a26, Ov002_ResolveRecoverRemovedTargets, 0, Ov002_CanActivateWithTwoListableCards, 0,
      Ov002_ChooseMultipleListTargets },
    { 0x1a28, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOpposingAffectedCard, 0,
      Ov002_StartOptionalAfterCardChecks, 0 },
    { 0x1a29, Ov002_ResolveApplyOpponentEffectWithValue, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x1a2a, Ov002_ResolveApplyOpponentEffectWithValue, 0, Ov002_CanActivateWithoutSlotCheck, 0,
      0 },
    { 0x1a30, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotOtherSpellTrap,
      Ov002_CanActivateWithSlotCounter, 0, 0 },
    { 0x1a37, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateSpecialSummonWithFreeZone, 0, 0 },
    { 0x1a40, Ov002_ResolveChangeLifePointsIfActive, 0, 0, 0, 0 },
    { CHIMERATECH_OVERDRAGON, Ov002_ResolveChimeratechOverdragon,
      Ov002_FitsSlotOtherOwnAffectedCard, 0, 0, 0 },
    { 0x1a50, Ov002_ResolveSummonHandCopyOrRevealHand, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { CYBER_SUMMON_BLASTER, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { SUBMARINEROID, Ov002_ResolveTurnSelfToDefence, 0, Ov002_CanActivateInAttackPosition,
      Ov002_StartOptionalActivation, 0 },
    { 0x1a58, Ov002_ResolveReviveEventCopyInFaceUpDefence, 0, Ov002_CanActivateOncePerTurn,
      Ov002_StartOptionalGraveSummonAndMarkUse, 0 },
    { 0x1a59, Ov002_ResolveRecoverLocatedGraveCopy, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x1a63, Ov002_ResolveDrawAfterActivationRecheck, 0, Ov002_CanActivateInDefencePosition, 0,
      0 },
    { 0x1a65, Ov002_ResolveHalveOpponentLifeRoundedUp, 0,
      Ov002_CanActivateWithCurrentTurnSlotEffect, 0, 0 },
    { D_CHAIN, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1a6d, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn,
      Ov002_StartNeosFusionReturn, 0 },
    { ELEMENTAL_HERO_AQUA_NEOS, Ov002_ResolveReturnActiveSelfToDeck, 0,
      Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1a6f, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn,
      Ov002_StartNeosFusionReturn, 0 },
    { BLACK_STEGO, Ov002_ResolveTurnSelfToDefence, 0, Ov002_CanActivateInAttackPosition, 0, 0 },
    { 0x1a7a, Ov002_ResolveRemoveSelfKeepingEffects, 0, 0, 0, 0 },
    { FUTURE_FUSION, Ov002_ResolveDelayedFusionFromDeck, 0, Ov002_CanActivateFutureFusion, 0, 0 },
    { ELEMENTAL_HERO_AIRMAN, Ov002_ResolveElementalHeroAirman, Ov002_FitsSlotOtherSpellTrap,
      Ov002_CanActivateWithoutSlotCheck, Ov002_StartOfferEffectModesAndActivate, 0 },
    { 0x1a90, Ov002_ResolveAddTargetCounterByEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateWithoutSlotCheck, Ov002_StartCheckSourceAndQueueActivation,
      Ov002_ChooseFieldTarget },
    { 0x1a92, Ov002_ResolveAddSelfCounterByEffect, 0, 0, 0, 0 },
    { 0x1a93, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithSlotMark,
      Ov002_StartOptionalExtraAttack, 0 },
    { 0x1a95, Ov002_ResolveReviveRecordedMonsterWithEffect, 0,
      Ov002_CanActivateSummonStoredGraveCopy, 0, 0 },
    { 0x1a97, Ov002_ResolveMarkPlayerThenSearchDeck, 0, Ov002_CanActivateWithCardsInOwnDeck,
      Ov002_StartOptionalActivation, 0 },
    { CYCLONE_BLADE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroySpellTrapTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1a9f, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOtherSpellTrap, 0, 0, 0 },
    { CYBERDARK_HORN, Ov002_ResolveEquipGraveMonsterWithCaptureLink, 0, 0, 0,
      Ov002_ChooseListTarget },
    { CYBERDARK_EDGE, Ov002_ResolveEquipGraveMonsterWithCaptureLink, 0, 0, 0,
      Ov002_ChooseListTarget },
    { CYBERDARK_KEEL, Ov002_ResolveCyberdarkKeel, 0, Ov002_CanActivateCyberdarkKeel, 0,
      Ov002_ChooseCyberdarkKeel },
    { CYBERDARK_DRAGON, Ov002_ResolveEquipGraveMonsterWithCaptureLink, 0, 0, 0,
      Ov002_ChooseListTarget },
    { ANCIENT_GEAR_ENGINEER, Ov002_ResolveDestroyTarget,
      Ov002_FitsSlotDestroyOpposingSpellTrapTarget, 0, 0, Ov002_ChooseFieldTarget },
    { ANCIENT_GEAR_FIST, Ov002_ResolveAncientGearFist, 0, Ov002_CanActivateAgainstOtherCombatant,
      0, 0 },
    { 0x1aca, Ov002_ResolveSetOrCopyAttackerStats, 0, Ov002_CanActivateEnemyMainPhaseTrapMonster,
      0, 0 },
    { 0x1ad6, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSendSelfWithCapture,
      Ov002_StartOptionalLevelUp, 0 },
    { 0x1ad7, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSendSelfWithCapture,
      Ov002_StartOptionalLevelUp, 0 },
    { 0x1adc, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark,
      Ov002_StartOptionalLevelUp, 0 },
    { 0x1add, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark,
      Ov002_StartOptionalLevelUp, 0 },
    { BLAST_ASMODIAN, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1ae9, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1aea, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingCardTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1b1a, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { LIGHT_LASER, Ov002_ResolveLightLaser, 0, Ov002_CanActivateAgainstOtherCombatant, 0, 0 },
    { 0x1b2d, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b4c, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn,
      Ov002_StartNeosFusionReturn, 0 },
    { 0x1b4d, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn,
      Ov002_StartNeosFusionReturn, 0 },
    { 0x1b4e, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn,
      Ov002_StartNeosFusionReturn, 0 },
    { 0x1b4f, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { MASKED_CHOPPER, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateOnOpposingBattleDestruction, 0, 0 },
};
