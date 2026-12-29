/* gOv002_Category1EffectRecords: the effects that start by themselves, for a card on the field.
 * Sorted by card number; Ov002_FindEffectRecord searches it. */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_FitsSlotTrapOrSetDestruction;
extern CardFunction Ov002_FitsSlotOpposingMonsterTarget;
extern CardFunction Ov002_FitsSlotDestroyOpposingMonsterTarget;
extern CardFunction Ov002_FitsSlotTargetableOpposingMonster;
extern CardFunction Ov002_FitsSlotTakeControlTarget;
extern CardFunction Ov002_FitsSlotEquipTarget;
extern CardFunction Ov002_FitsSlotDestroyOtherFaceUpLowAtk;
extern CardFunction Ov002_FitsSlotSpellOrSetDestruction;
extern CardFunction Ov002_FitsSlotDestroyFaceUpTargetByRule;
extern CardFunction Ov002_FitsSlotFaceUpTargetByCardRule;
extern CardFunction Ov002_FitsSlotDestroyOpposingMonsters;
extern CardFunction Ov002_FitsSlotFaceUpMonsterTarget;
extern CardFunction Ov002_FitsSlotExchangeControl;
extern CardFunction Ov002_FitsSlotDestroyMonsterTarget;
extern CardFunction Ov002_FitsSlotMonsterTarget;
extern CardFunction Ov002_FitsSlotFaceUpMonsterForMassDestruction;
extern CardFunction Ov002_FitsSlotFaceUpGroupEffect;
extern CardFunction Ov002_FitsSlotDestroySetSpellTrap;
extern CardFunction Ov002_FitsSlotDestroyOtherFaceUpSpellTrap;
extern CardFunction Ov002_FitsSlotTargetableMonster;
extern CardFunction Ov002_FitsSlotEctoplasmer;
extern CardFunction Ov002_FitsSlotTurnMonsterFaceDown;
extern CardFunction Ov002_FitsSlotCyberRaider;
extern CardFunction Ov002_FitsSlotOpposingFaceUpMonsterTarget;
extern CardFunction Ov002_FitsSlotDestroyAllOtherSpellTraps;
extern CardFunction Ov002_FitsSlotDestroyOpposingSpellTraps;
extern CardFunction Ov002_FitsSlotDestroyOtherSpellTrap;
extern CardFunction Ov002_FitsSlotOtherSpellTrap;
extern CardFunction Ov002_FitsSlotDestroyOpposingSpellTrapTarget;
extern CardFunction Ov002_FitsSlotTakeControlFaceUpByRule;
extern CardFunction Ov002_FitsSlotGearfriedTheIronKnight;
extern CardFunction Ov002_FitsSlotOpposingSetDefenceMonster;
extern CardFunction Ov002_FitsSlotOpposingFaceUpLevelFour;
extern CardFunction Ov002_FitsSlotOwnFaceUpTargetByCardRule;
extern CardFunction Ov002_FitsSlotAncientLamp;
extern CardFunction Ov002_FitsSlotTargetOtherSpellTrap;
extern CardFunction Ov002_FitsSlotOwnTargetExceptStoredSlot;
extern CardFunction Ov002_FitsSlotBlindDestruction;
extern CardFunction Ov002_FitsSlotGuardianSphinx;
extern CardFunction Ov002_FitsSlotOpposingSetSpellTrap;
extern CardFunction Ov002_FitsSlotTheLastWarriorFromAnotherPlanet;
extern CardFunction Ov002_FitsSlotOtherFaceUpMonster;
extern CardFunction Ov002_FitsSlotDestroyDefenceMonster;
extern CardFunction Ov002_FitsSlotOpposingFaceUpNonTokenTarget;
extern CardFunction Ov002_FitsSlotFaceUpTargetWithDifferentId;
extern CardFunction Ov002_FitsSlotBattleDamageEventMonster;
extern CardFunction Ov002_FitsSlotOwnFaceUpMonsterByRule;
extern CardFunction Ov002_FitsSlotDestroySpellTrapTarget;
extern CardFunction Ov002_FitsSlotTributeOtherMonster;
extern CardFunction Ov002_FitsSlotTakeControlByAttribute;
extern CardFunction Ov002_FitsSlotTargetOpposingSetCard;
extern CardFunction Ov002_FitsSlotDestroyOpposingCardTarget;
extern CardFunction Ov002_FitsSlotOpposingCardTarget;
extern CardFunction Ov002_FitsSlotDestructibleCardTarget;
extern CardFunction Ov002_FitsSlotOpposingAffectedCard;
extern CardFunction Ov002_FitsSlotSetCard;
extern CardFunction Ov002_FitsSlotSpellCounterCapacity;
extern CardFunction Ov002_FitsSlotSpellCounterTarget;
extern CardFunction Ov002_FitsSlotDarkScorpionChickTheYellow;
extern CardFunction Ov002_FitsSlotDestroyOtherSetCard;
extern CardFunction Ov002_FitsSlotFaceUpMonsterByStoredAttack;
extern CardFunction Ov002_FitsSlotDestroyFaceUpSpell;
extern CardFunction Ov002_FitsSlotOtherOwnAffectedCard;
extern CardFunction Ov002_StartPayLifePoints;
extern CardFunction Ov002_StartOptionalActivation;
extern CardFunction Ov002_StartOptionalLifePointCost;
extern CardFunction Ov002_StartOptionalSelfTribute;
extern CardFunction Ov002_StartCheckSourceAndQueueActivation;
extern CardFunction Ov002_StartOptionalPay2000;
extern CardFunction Ov002_StartOptionalPaymentExceptStandby;
extern CardFunction Ov002_StartRequireSameFaceUpCard;
extern CardFunction Ov002_StartJigenBakudan;
extern CardFunction Ov002_StartChooseEffectAndPayCost;
extern CardFunction Ov002_StartOptionalSpecialSummon;
extern CardFunction Ov002_StartRemoveThreeFromDeckTop;
extern CardFunction Ov002_StartChooseTwoRandomHandCards;
extern CardFunction Ov002_StartSpiritReturnOrEffect;
extern CardFunction Ov002_StartOfferEffectModesAndActivate;
extern CardFunction Ov002_StartDarkRoomOfNightmare;
extern CardFunction Ov002_StartOptionalHandSummonExceptDamage;
extern CardFunction Ov002_StartOptionalShowHandCardAndReturn;
extern CardFunction Ov002_StartOptionalExtraAttack;
extern CardFunction Ov002_StartHeartOfTheUnderdog;
extern CardFunction Ov002_StartDarkMagicianOfChaos;
extern CardFunction Ov002_StartSkullDescoveryKnight;
extern CardFunction Ov002_StartSendSarcophagusSet;
extern CardFunction Ov002_StartOptionalLevelUp;
extern CardFunction Ov002_StartLevelUpOnEventsTwoOrFive;
extern CardFunction Ov002_StartOptionalSummonFromHand;
extern CardFunction Ov002_StartSilentMagicianLV4;
extern CardFunction Ov002_StartOptionalRemoveGraveSelection;
extern CardFunction Ov002_StartConsumePlayerEffectValue;
extern CardFunction Ov002_StartOptionalAfterCardChecks;
extern CardFunction Ov002_StartOptionalExtraAttackOnBattleDamage;
extern CardFunction Ov002_StartMarkSelfDestroyOrSummon;
extern CardFunction Ov002_StartOptionalGraveSummonAndMarkUse;
extern CardFunction Ov002_StartNeosFusionReturn;
extern CardFunction Ov002_CanActivateOncePerTurn;
extern CardFunction Ov002_CanActivateSpecialSummonWithFreeZone;
extern CardFunction Ov002_CanActivateSpecialSummonFromList;
extern CardFunction Ov002_CanActivateWithListableCard;
extern CardFunction Ov002_CanActivateWithCardsInOwnDeck;
extern CardFunction Ov002_CanActivateStandbyTributeForTwoTargets;
extern CardFunction Ov002_CanActivateWithOpposingZoneOrStandby;
extern CardFunction Ov002_CanActivateOutsideBattlePhase;
extern CardFunction Ov002_CanActivateJigenBakudan;
extern CardFunction Ov002_CanActivateDefenceBattleOrTurnMark;
extern CardFunction Ov002_CanActivateWithHandAndSummonPermission;
extern CardFunction Ov002_CanActivateWithCardsInOpposingHand;
extern CardFunction Ov002_CanActivateRemoveFromOpposingGrave;
extern CardFunction Ov002_CanActivateAppropriate;
extern CardFunction Ov002_CanActivateInspection;
extern CardFunction Ov002_CanActivateEquipLinkOrDefenceBattle;
extern CardFunction Ov002_CanActivateTheEyeOfTruth;
extern CardFunction Ov002_CanActivateSliferTheSkyDragon;
extern CardFunction Ov002_CanActivateTheWingedDragonOfRa;
extern CardFunction Ov002_CanActivateKingTigerWanghu;
extern CardFunction Ov002_CanActivateKineticSoldier;
extern CardFunction Ov002_CanActivateFairyBox;
extern CardFunction Ov002_CanActivateDrawUnlessOpponentBlocks;
extern CardFunction Ov002_CanActivateInAttackPosition;
extern CardFunction Ov002_CanActivateInDefencePosition;
extern CardFunction Ov002_CanActivateDestinyBoard;
extern CardFunction Ov002_CanActivateDefenceBattleEvent;
extern CardFunction Ov002_CanActivateWithTwoListableCards;
extern CardFunction Ov002_CanActivateWhileSameEquipAttached;
extern CardFunction Ov002_CanActivateLifeAbsorbingMachine;
extern CardFunction Ov002_CanActivateBattleAgainstStoredType;
extern CardFunction Ov002_CanActivateSpiritReturnOrEffect;
extern CardFunction Ov002_CanActivateSpiritsInvitation;
extern CardFunction Ov002_CanActivateAgainstFaceDownDefender;
extern CardFunction Ov002_CanActivateAttackedFaceDownDefender;
extern CardFunction Ov002_CanActivateWithCardsInOpposingDeck;
extern CardFunction Ov002_CanActivateMirageOfNightmare;
extern CardFunction Ov002_CanActivateOrdealOfATraveler;
extern CardFunction Ov002_CanActivateSummonTwoFromList;
extern CardFunction Ov002_CanActivateSummonWithNonemptyDeck;
extern CardFunction Ov002_CanActivateGravekeepersAssailant;
extern CardFunction Ov002_CanActivateEnemyOwnedMonsterToGrave;
extern CardFunction Ov002_CanActivateFaceUpAttackEnemyToGrave;
extern CardFunction Ov002_CanActivateDamageOrHandSummon;
extern CardFunction Ov002_CanActivateOnOpposingBattleLoss;
extern CardFunction Ov002_CanActivateShinatoKingOfAHigherPlane;
extern CardFunction Ov002_CanActivateSummonWithNamedAlly;
extern CardFunction Ov002_CanActivateWithListableHandEntry;
extern CardFunction Ov002_CanActivateOpposingMonsterToGrave;
extern CardFunction Ov002_CanActivateOnOpposingBattleDestruction;
extern CardFunction Ov002_CanActivateExtraAttack;
extern CardFunction Ov002_CanActivateWithOtherHandCard;
extern CardFunction Ov002_CanActivateOnInsectBattleLoss;
extern CardFunction Ov002_CanActivateMonsterToGraveByBattle;
extern CardFunction Ov002_CanActivateAgainstHighDefence;
extern CardFunction Ov002_CanActivateSkullDescoveryKnight;
extern CardFunction Ov002_CanActivateBattleGraveWithEnemyHand;
extern CardFunction Ov002_CanActivateSummonAfterEnemyGraveEvent;
extern CardFunction Ov002_CanActivateTheFirstSarcophagus;
extern CardFunction Ov002_CanActivateHumanWaveTactics;
extern CardFunction Ov002_CanActivateWithSlotFlag16Or17;
extern CardFunction Ov002_CanActivateBattleGraveWithFlag14;
extern CardFunction Ov002_CanActivateLevelUpWithTurnMark;
extern CardFunction Ov002_CanActivateLevelUpOrDraw;
extern CardFunction Ov002_CanActivateLevelUpOrHitSetDefender;
extern CardFunction Ov002_CanActivateSendSelfToLevelUp;
extern CardFunction Ov002_CanActivateAgainstFaceUpDefender;
extern CardFunction Ov002_CanActivateExtraAttackWithWind;
extern CardFunction Ov002_CanActivateOjamaKing;
extern CardFunction Ov002_CanActivateWithSourceSlotEffect;
extern CardFunction Ov002_CanActivateLevelUpWithSlotFlagsClear;
extern CardFunction Ov002_CanActivateSilentSwordsmanLV5;
extern CardFunction Ov002_CanActivateSilentMagicianLV4;
extern CardFunction Ov002_CanActivateOnSummonWithListMinimum;
extern CardFunction Ov002_CanActivateHandSummonWithOneOrFewer;
extern CardFunction Ov002_CanActivateRemoveFromOwnGrave;
extern CardFunction Ov002_CanActivateElementalHeroBubbleman;
extern CardFunction Ov002_CanActivateEndPhaseWithHand;
extern CardFunction Ov002_CanActivateDesFrog;
extern CardFunction Ov002_CanActivateOnAttackOfFaceUpDefender;
extern CardFunction Ov002_CanActivateEquipFromList;
extern CardFunction Ov002_CanActivateOnNonDirectAttack;
extern CardFunction Ov002_CanActivateAgainstLowLevelDefender;
extern CardFunction Ov002_CanActivatePlayOrSummonWithSlotMark;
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
extern CardFunction Ov002_CanActivateEnemyMainPhaseTrapMonster;
extern CardFunction Ov002_CanActivateSendSelfWithCapture;
extern CardFunction Ov002_ResolveDestroyTarget;
extern CardFunction Ov002_ResolveDestroyFittingSlots;
extern CardFunction Ov002_ResolveLifePointChanges;
extern CardFunction Ov002_ResolveDrawCards;
extern CardFunction Ov002_ResolveSpecialSummonFromHand;
extern CardFunction Ov002_ResolveDestroyJarAndTurnDragons;
extern CardFunction Ov002_ResolveAddDeckChoiceToHand;
extern CardFunction Ov002_ResolveCastleOfDarkIllusions;
extern CardFunction Ov002_ResolveRevealAndTestForDestruction;
extern CardFunction Ov002_ResolveRecoverGraveTargets;
extern CardFunction Ov002_ResolveRandomOpponentDiscard;
extern CardFunction Ov002_ResolveShuffleOwnDeck;
extern CardFunction Ov002_ResolveReorderDeckTop;
extern CardFunction Ov002_ResolveRemoveBothBattleMonsters;
extern CardFunction Ov002_ResolveApplyEffectToSelf;
extern CardFunction Ov002_ResolveSummonNamedListChoice;
extern CardFunction Ov002_ResolveDestroyUpToTwoTargets;
extern CardFunction Ov002_ResolveGain3000OrLose5000;
extern CardFunction Ov002_ResolveReturnHandChoicesToDeck;
extern CardFunction Ov002_ResolveTheBistroButcher;
extern CardFunction Ov002_ResolveReturnTargetToHand;
extern CardFunction Ov002_ResolveChangeSidesOrLifePoints;
extern CardFunction Ov002_ResolveMillOpponentDeck;
extern CardFunction Ov002_ResolveRevealTargetBriefly;
extern CardFunction Ov002_ResolveDestroySwordsAndGrantEffect;
extern CardFunction Ov002_ResolveDestroySelectedSlots;
extern CardFunction Ov002_ResolveMorphingJar;
extern CardFunction Ov002_ResolveReturnChosenSlotsToHand;
extern CardFunction Ov002_ResolveHirosShadowScout;
extern CardFunction Ov002_ResolveSetNextTurnCounter;
extern CardFunction Ov002_ResolveSwapControlWithTarget;
extern CardFunction Ov002_ResolveLinkTargetToActiveMonster;
extern CardFunction Ov002_ResolveJigenBakudan;
extern CardFunction Ov002_ResolveAttachOrDestroyEquippedMonster;
extern CardFunction Ov002_ResolveSearchDeckWithAutoSelection;
extern CardFunction Ov002_ResolveReviveGraveTarget;
extern CardFunction Ov002_ResolveCyberRaider;
extern CardFunction Ov002_ResolveParasiteParacide;
extern CardFunction Ov002_ResolveLittleWinguard;
extern CardFunction Ov002_ResolveDrillBug;
extern CardFunction Ov002_ResolveChangeTargetPosition;
extern CardFunction Ov002_ResolveTurnSelfToDefence;
extern CardFunction Ov002_ResolveCopycat;
extern CardFunction Ov002_ResolveDrawThenDiscard;
extern CardFunction Ov002_ResolveEctoplasmer;
extern CardFunction Ov002_ResolveDestroyByExtremeStat;
extern CardFunction Ov002_ResolveRemoveGraveTargets;
extern CardFunction Ov002_ResolveApplyKindTwoToTarget;
extern CardFunction Ov002_ResolveChangeTargetControl;
extern CardFunction Ov002_ResolveRevealHiddenCards;
extern CardFunction Ov002_ResolveReturnAttackerToHand;
extern CardFunction Ov002_ResolveDiscardChosenOpponentCard;
extern CardFunction Ov002_ResolveReturnFittingSlotsToHand;
extern CardFunction Ov002_ResolveCyberJar;
extern CardFunction Ov002_ResolveSummonDeckChoiceByPosition;
extern CardFunction Ov002_ResolveSummonCopiesAfterLifeChange;
extern CardFunction Ov002_ResolveReviveBothOnKindTwo;
extern CardFunction Ov002_ResolveForcedRequisition;
extern CardFunction Ov002_ResolveInspection;
extern CardFunction Ov002_ResolveMorphingJar2;
extern CardFunction Ov002_ResolveEquipSelfOrChangeLifePoints;
extern CardFunction Ov002_ResolveSkipOpponentDraw;
extern CardFunction Ov002_ResolveDestroyOnActivationRecheck;
extern CardFunction Ov002_ResolveTheWingedDragonOfRa;
extern CardFunction Ov002_ResolveSwitchFittingPositions;
extern CardFunction Ov002_ResolveReviveCompleteMaterialGroup;
extern CardFunction Ov002_ResolveApplySelfBattleEffect;
extern CardFunction Ov002_ResolveSlateWarrior;
extern CardFunction Ov002_ResolveApplyOpposingPlayerEffectByTurn;
extern CardFunction Ov002_ResolveMucusYolk;
extern CardFunction Ov002_ResolveRigrasLeever;
extern CardFunction Ov002_ResolveRocketWarrior;
extern CardFunction Ov002_ResolveFairyBox;
extern CardFunction Ov002_ResolveSummonFilteredDeckChoice;
extern CardFunction Ov002_ResolveRevealAndTestEffectMonster;
extern CardFunction Ov002_ResolveBlockSelectedZones;
extern CardFunction Ov002_ResolveFieldSpellAndLifeChanges;
extern CardFunction Ov002_ResolveRecheckLifePointEffect;
extern CardFunction Ov002_ResolveDestinyBoard;
extern CardFunction Ov002_ResolveApplySelfSlotEffect;
extern CardFunction Ov002_ResolveSummonFusionWithEffectId;
extern CardFunction Ov002_ResolveChangeFittingTargetPosition;
extern CardFunction Ov002_ResolveGilasaurus;
extern CardFunction Ov002_ResolveReturnRemainingPairToHand;
extern CardFunction Ov002_ResolveRedirectAttackToStoredTarget;
extern CardFunction Ov002_ResolveBlindDestruction;
extern CardFunction Ov002_ResolveLifeAbsorbingMachine;
extern CardFunction Ov002_ResolveMarkPlayerThenSearchDeck;
extern CardFunction Ov002_ResolveReturnTargetToHandOrDeck;
extern CardFunction Ov002_ResolveApplyBattleEffectOnEvent13;
extern CardFunction Ov002_ResolveSetTargetFaceDownDefence;
extern CardFunction Ov002_ResolveFiberJar;
extern CardFunction Ov002_ResolveSpiritReturnOrEffect;
extern CardFunction Ov002_ResolveOminousFortunetelling;
extern CardFunction Ov002_ResolveSpiritsInvitation;
extern CardFunction Ov002_ResolveReviveOrSendChosenDeckKind;
extern CardFunction Ov002_ResolveDestroyBattleDefender;
extern CardFunction Ov002_ResolveGuardianSphinx;
extern CardFunction Ov002_ResolveDiceDuelDamage;
extern CardFunction Ov002_ResolveSendDeckChoiceToGrave;
extern CardFunction Ov002_ResolveDonZaloog;
extern CardFunction Ov002_ResolveMirageOfNightmare;
extern CardFunction Ov002_ResolveOrdealOfATraveler;
extern CardFunction Ov002_ResolveSummonSingleToken;
extern CardFunction Ov002_ResolveNeedleWall;
extern CardFunction Ov002_ResolveApplyKindThreeToTarget;
extern CardFunction Ov002_ResolveReturnOpponentGraveCopyToDeck;
extern CardFunction Ov002_ResolveChooseDeckTopOrHand;
extern CardFunction Ov002_ResolveApplyEffectToOpponent;
extern CardFunction Ov002_ResolveMillOneOpponentCard;
extern CardFunction Ov002_ResolveDiscardOrSummonFromHand;
extern CardFunction Ov002_ResolveApplyPlayerEffectWithCopy;
extern CardFunction Ov002_ResolveRemoveChosenGraveCopies;
extern CardFunction Ov002_ResolveAddOneSelfCounter;
extern CardFunction Ov002_ResolveAddCountersToFittingSlots;
extern CardFunction Ov002_ResolveCliffTheTrapRemover;
extern CardFunction Ov002_ResolveApprenticeMagician;
extern CardFunction Ov002_ResolveExcavateDeckForSpellTrap;
extern CardFunction Ov002_ResolveSenriEye;
extern CardFunction Ov002_ResolveRemoveActiveSelfFromPlay;
extern CardFunction Ov002_ResolveEquipGraveTargetToSelf;
extern CardFunction Ov002_ResolveDarkScorpionChickTheYellow;
extern CardFunction Ov002_ResolveApplyOpponentEffectWithValue;
extern CardFunction Ov002_ResolveDarkScorpionGorgTheStrong;
extern CardFunction Ov002_ResolveDarkScorpionMeanaeTheThorn;
extern CardFunction Ov002_ResolveShuffleGraveTargetsIntoDeck;
extern CardFunction Ov002_ResolveSasukeSamurai3;
extern CardFunction Ov002_ResolveGrantSelfExtraAttack;
extern CardFunction Ov002_ResolveStumbling;
extern CardFunction Ov002_ResolveRecoverRemovedTargets;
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
extern CardFunction Ov002_ResolveReviveEligibleGroupMembers;
extern CardFunction Ov002_ResolveReturnGraveChoiceToDeck;
extern CardFunction Ov002_ResolveShuffleRandomHandCardIntoDeck;
extern CardFunction Ov002_ResolvePlaceGraveCopyInPositionOne;
extern CardFunction Ov002_ResolveTheFirstSarcophagus;
extern CardFunction Ov002_ResolveHumanWaveTactics;
extern CardFunction Ov002_ResolveRemoveFittingSlotsOrBurySelf;
extern CardFunction Ov002_ResolveSummonFromListOrDraw;
extern CardFunction Ov002_ResolveLevelUpOrDestroyDefender;
extern CardFunction Ov002_ResolveDiscardDeclaredNameOrRandom;
extern CardFunction Ov002_ResolveGreed;
extern CardFunction Ov002_ResolveSilentMagicianLV4;
extern CardFunction Ov002_ResolveMysticSwordsmanLV6;
extern CardFunction Ov002_ResolveSasukeSamurai4;
extern CardFunction Ov002_ResolveThestalosTheFirestormMonarch;
extern CardFunction Ov002_ResolveDestroySameSourceCopy;
extern CardFunction Ov002_ResolveRemoveOneSelfCounter;
extern CardFunction Ov002_ResolveDrawPlusFaceUpCopies;
extern CardFunction Ov002_ResolveTurnBattlePartnerToDefence;
extern CardFunction Ov002_ResolveSummonMoreCopiesFromDeck;
extern CardFunction Ov002_ResolveEquipAndTakeControlOrChangeLife;
extern CardFunction Ov002_ResolveDrawThenReturnHandCard;
extern CardFunction Ov002_ResolveSendHandCardsBySideFlags;
extern CardFunction Ov002_ResolveSwapSelectedControl;
extern CardFunction Ov002_ResolveLinkAndTakeControl;
extern CardFunction Ov002_ResolveDestroyCountedTargets;
extern CardFunction Ov002_ResolveSummonOrBranchByStoredType;
extern CardFunction Ov002_ResolveDestroySelfOrDraw;
extern CardFunction Ov002_ResolveDesFrog;
extern CardFunction Ov002_ResolvePrepareToStrikeBack;
extern CardFunction Ov002_ResolveEquipListChoiceToSelectedSlot;
extern CardFunction Ov002_ResolveSwitchTargetOnFlagTwo;
extern CardFunction Ov002_ResolveDiscardOneOwnCard;
extern CardFunction Ov002_ResolveWhiteHornsD;
extern CardFunction Ov002_ResolveLoseCounterOnCoinResult;
extern CardFunction Ov002_ResolveGiveControlOrRemoveGraveCards;
extern CardFunction Ov002_ResolvePickAttributesOrDestroyDefender;
extern CardFunction Ov002_ResolveMillOpponentIfActive;
extern CardFunction Ov002_ResolveChooseEffectByGraveCount;
extern CardFunction Ov002_ResolveElementalHeroErikshieler;
extern CardFunction Ov002_ResolveChangeLifePointsIfActive;
extern CardFunction Ov002_ResolveDestroyThenPlaceListChoice;
extern CardFunction Ov002_ResolveDestinyHeroDreadmaster;
extern CardFunction Ov002_ResolveMarkSelfDestroyOrSummon;
extern CardFunction Ov002_ResolveDivideCounterOrMarkSelf;
extern CardFunction Ov002_ResolveSendSelfToGraveOrDraw;
extern CardFunction Ov002_ResolveSendActiveSelfToGrave;
extern CardFunction Ov002_ResolveDrawIfActive;
extern CardFunction Ov002_ResolveChimeratechOverdragon;
extern CardFunction Ov002_ResolveSummonHandCopyOrRevealHand;
extern CardFunction Ov002_ResolveRecoverLocatedGraveCopy;
extern CardFunction Ov002_ResolveDrawAfterActivationRecheck;
extern CardFunction Ov002_ResolveHalveOpponentLifeRoundedUp;
extern CardFunction Ov002_ResolveReturnActiveSelfToDeck;
extern CardFunction Ov002_ResolveRemoveSelfKeepingEffects;
extern CardFunction Ov002_ResolveElementalHeroAirman;
extern CardFunction Ov002_ResolveAddTargetCounterByEffect;
extern CardFunction Ov002_ResolveAddSelfCounterByEffect;
extern CardFunction Ov002_ResolveReviveRecordedMonsterWithEffect;
extern CardFunction Ov002_ResolveCyberdarkKeel;
extern CardFunction Ov002_ResolveEquipGraveMonsterWithLink13;
extern CardFunction Ov002_ResolveAncientGearFist;
extern CardFunction Ov002_ResolveSetOrCopyAttackerStats;
extern CardFunction Ov002_ResolveLightLaser;
extern CardFunction Ov002_CanActivateFutureFusion;
extern CardFunction Ov002_ResolveDelayedFusionFromDeck;
extern CardFunction Ov002_ChooseFieldTarget;
extern CardFunction Ov002_ChooseListTarget;
extern CardFunction Ov002_ChooseOpponent;
extern CardFunction Ov002_ChooseDistinctFieldTargets;
extern CardFunction Ov002_ChoosePenguinSoldier;
extern CardFunction Ov002_ChooseFieldTargetIfSourcePresent;
extern CardFunction Ov002_ChooseGraveRemovalTargets;
extern CardFunction Ov002_ChooseMultipleListTargets;
extern CardFunction Ov002_ChooseDeclaredCardName;
extern CardFunction Ov002_ChooseFieldTargetForOptionOne;
extern CardFunction Ov002_ChooseDistinctModeTenSlots;
extern CardFunction Ov002_ChooseOptionalSecondFieldTarget;
extern CardFunction Ov002_ChooseMonsterTypeExceptEvent13;
extern CardFunction Ov002_ChooseFieldTargetForOptionTwo;
extern CardFunction Ov002_ChooseSpiritFieldTarget;
extern CardFunction Ov002_ChooseTwoOpposingAndOneOwn;
extern CardFunction Ov002_ChooseAttribute;
extern CardFunction Ov002_ChooseOptionalListTarget;
extern CardFunction Ov002_ChooseOptionalDistinctTargets;
extern CardFunction Ov002_ChooseOjamaKing;
extern CardFunction Ov002_ChooseEquipTargetIfSourcePresent;
extern CardFunction Ov002_ChooseFieldOrSummonListTarget;
extern CardFunction Ov002_ChooseStoreDefenderCopy;
extern CardFunction Ov002_ChooseOpponentPicksOwnGraveOnEventFive;
extern CardFunction Ov002_ChooseCyberdarkKeel;
extern CardFunction Ov002_CanActivateWithoutSlotCheck;

const CardEffect gOv002_Category1EffectRecords[477] = {
    { 0x0fce, Ov002_ResolveDestroyJarAndTurnDragons, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x0ff9, Ov002_ResolveCastleOfDarkIllusions, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x0ffa, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotTrapOrSetDestruction, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x1005, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x100c, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseListTarget },
    { 0x1018, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x101e, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1048, Ov002_ResolveShuffleOwnDeck, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x104c, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1051, Ov002_ResolveReorderDeckTop, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1082, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1086, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotTrapOrSetDestruction, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x10a6, Ov002_ResolveRemoveBothBattleMonsters, 0, 0, 0, 0 },
    { 0x10b0, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1147, Ov002_ResolveDestroyUpToTwoTargets, Ov002_FitsSlotDestroyOtherFaceUpLowAtk, Ov002_CanActivateStandbyTributeForTwoTargets, Ov002_StartOptionalSelfTribute, Ov002_ChooseDistinctFieldTargets },
    { 0x1152, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseListTarget },
    { 0x1174, Ov002_ResolveGain3000OrLose5000, 0, Ov002_CanActivateWithoutSlotCheck, Ov002_StartCheckSourceAndQueueActivation, 0 },
    { 0x117b, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotSpellOrSetDestruction, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x118a, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1190, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, Ov002_StartOptionalPay2000, 0 },
    { 0x1197, Ov002_ResolveReturnHandChoicesToDeck, 0, 0, 0, 0 },
    { 0x119a, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTargetByRule, 0, 0, Ov002_ChooseFieldTarget },
    { 0x119b, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x11b1, Ov002_ResolveTheBistroButcher, 0, 0, 0, 0 },
    { 0x11c2, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x11c3, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x11c9, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x11cf, Ov002_ResolveChangeSidesOrLifePoints, 0, Ov002_CanActivateWithOpposingZoneOrStandby, Ov002_StartOptionalPaymentExceptStandby, 0 },
    { 0x11d8, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x11ea, Ov002_ResolveRevealTargetBriefly, Ov002_FitsSlotTargetOpposingSetCard, 0, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x11ed, Ov002_ResolveDestroySwordsAndGrantEffect, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x11f0, Ov002_ResolveDestroySelectedSlots, Ov002_FitsSlotDestroySetSpellTrap, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseDistinctFieldTargets },
    { 0x11f5, Ov002_ResolveMorphingJar, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1200, Ov002_ResolveReturnChosenSlotsToHand, Ov002_FitsSlotMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChoosePenguinSoldier },
    { 0x1209, Ov002_ResolveHirosShadowScout, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x120e, Ov002_ResolveSetNextTurnCounter, 0, 0, 0, 0 },
    { 0x1227, Ov002_ResolveSwapControlWithTarget, Ov002_FitsSlotTakeControlTarget, Ov002_CanActivateOutsideBattlePhase, Ov002_StartRequireSameFaceUpCard, Ov002_ChooseFieldTarget },
    { 0x1280, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotTargetableMonster, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x1282, Ov002_ResolveJigenBakudan, 0, Ov002_CanActivateJigenBakudan, Ov002_StartJigenBakudan, 0 },
    { 0x1286, Ov002_ResolveAttachOrDestroyEquippedMonster, 0, Ov002_CanActivateDefenceBattleOrTurnMark, 0, 0 },
    { 0x128a, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotTargetableOpposingMonster, 0, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x128e, Ov002_ResolveAddOneSelfCounter, 0, 0, 0, 0 },
    { 0x1293, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x1298, Ov002_ResolveCyberRaider, Ov002_FitsSlotCyberRaider, 0, Ov002_StartChooseEffectAndPayCost, Ov002_ChooseFieldTarget },
    { 0x129a, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x12a0, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x12a1, Ov002_ResolveParasiteParacide, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x12a3, Ov002_ResolveLittleWinguard, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x12a7, Ov002_ResolveDrillBug, 0, Ov002_CanActivateWithListableCard, Ov002_StartOptionalActivation, 0 },
    { 0x12a9, Ov002_ResolveChangeTargetPosition, Ov002_FitsSlotFaceUpMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x12ac, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x12b1, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotTheLastWarriorFromAnotherPlanet, 0, 0, 0 },
    { 0x12b4, Ov002_ResolveTurnSelfToDefence, 0, 0, 0, 0 },
    { 0x12bb, Ov002_ResolveCopycat, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x12dc, Ov002_ResolveEctoplasmer, Ov002_FitsSlotEctoplasmer, 0, 0, 0 },
    { 0x130c, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x130f, Ov002_ResolveRevealHiddenCards, Ov002_FitsSlotSetCard, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1310, Ov002_ResolveReturnAttackerToHand, 0, 0, 0, 0 },
    { 0x1322, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1331, Ov002_ResolveCyberJar, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1334, Ov002_ResolveAddDeckChoiceToHand, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x133b, Ov002_ResolveReviveBothOnKindTwo, 0, Ov002_CanActivateWithoutSlotCheck, Ov002_StartCheckSourceAndQueueActivation, 0 },
    { 0x1341, Ov002_ResolveAddDeckChoiceToHand, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x1353, Ov002_ResolveDrawCards, 0, Ov002_CanActivateAppropriate, 0, 0 },
    { 0x1354, Ov002_ResolveForcedRequisition, 0, 0, 0, 0 },
    { 0x1355, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1367, Ov002_ResolveInspection, 0, Ov002_CanActivateInspection, Ov002_StartPayLifePoints, 0 },
    { 0x1369, Ov002_ResolveMorphingJar2, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x136a, Ov002_ResolveSummonCopiesAfterLifeChange, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1370, Ov002_ResolveEquipSelfOrChangeLifePoints, 0, Ov002_CanActivateEquipLinkOrDefenceBattle, 0, 0 },
    { 0x137b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateTheEyeOfTruth, 0, 0 },
    { 0x1387, Ov002_ResolveDestroyOnActivationRecheck, 0, Ov002_CanActivateSliferTheSkyDragon, 0, 0 },
    { 0x1388, Ov002_ResolveTheWingedDragonOfRa, Ov002_FitsSlotDestroyMonsterTarget, Ov002_CanActivateTheWingedDragonOfRa, Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { 0x1398, Ov002_ResolveDestroyOnActivationRecheck, 0, Ov002_CanActivateKingTigerWanghu, 0, 0 },
    { 0x139f, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x13aa, Ov002_ResolveApplySelfBattleEffect, 0, Ov002_CanActivateKineticSoldier, 0, 0 },
    { 0x13ab, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x13ad, Ov002_ResolveSlateWarrior, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x13b0, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x13b1, Ov002_ResolveApplyOpposingPlayerEffectByTurn, 0, 0, 0, 0 },
    { 0x13b2, Ov002_ResolveMucusYolk, 0, 0, 0, 0 },
    { 0x13b4, Ov002_ResolveRigrasLeever, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x13b5, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingSpellTraps, 0, 0, 0 },
    { 0x13bd, Ov002_ResolveApplyEffectToOpponent, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x13c3, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotGearfriedTheIronKnight, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x13cb, Ov002_ResolveRocketWarrior, 0, 0, 0, 0 },
    { 0x13f0, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWhileSameEquipAttached, 0, 0 },
    { 0x13f3, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWhileSameEquipAttached, 0, 0 },
    { 0x13f9, Ov002_ResolveFairyBox, 0, Ov002_CanActivateFairyBox, 0, 0 },
    { 0x13ff, Ov002_ResolveSummonSingleToken, 0, 0, 0, 0 },
    { 0x1403, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawUnlessOpponentBlocks, Ov002_StartOptionalActivation, 0 },
    { 0x1412, Ov002_ResolveRevealAndTestEffectMonster, Ov002_FitsSlotOpposingSetDefenceMonster, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x1413, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingFaceUpLevelFour, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x142c, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x143e, Ov002_ResolveFieldSpellAndLifeChanges, 0, 0, Ov002_StartOptionalLifePointCost, 0 },
    { 0x1441, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { 0x144e, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, Ov002_StartRemoveThreeFromDeckTop, 0 },
    { 0x144f, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, Ov002_StartChooseTwoRandomHandCards, 0 },
    { 0x1450, Ov002_ResolveRecheckLifePointEffect, 0, Ov002_CanActivateInAttackPosition, 0, 0 },
    { 0x1451, Ov002_ResolveRecheckLifePointEffect, 0, Ov002_CanActivateInDefencePosition, 0, 0 },
    { 0x1454, Ov002_ResolveRecheckLifePointEffect, 0, 0, 0, 0 },
    { 0x1468, Ov002_ResolveDestinyBoard, 0, Ov002_CanActivateDestinyBoard, 0, 0 },
    { 0x1476, Ov002_ResolveRedirectAttackToStoredTarget, Ov002_FitsSlotAncientLamp, Ov002_CanActivateDefenceBattleEvent, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x147a, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1480, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateRemoveFromOpposingGrave, Ov002_StartOptionalActivation, Ov002_ChooseGraveRemovalTargets },
    { 0x1481, Ov002_ResolveSummonFusionWithEffectId, Ov002_FitsSlotTributeOtherMonster, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1485, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotOpposingFaceUpMonsterTarget, 0, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x1487, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotOpposingFaceUpMonsterTarget, 0, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x1488, Ov002_ResolveGilasaurus, 0, 0, 0, 0 },
    { 0x1489, Ov002_ResolveReturnRemainingPairToHand, Ov002_FitsSlotTargetOtherSpellTrap, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseDistinctModeTenSlots },
    { 0x148a, Ov002_ResolveRedirectAttackToStoredTarget, Ov002_FitsSlotOwnTargetExceptStoredSlot, 0, 0, Ov002_ChooseFieldTarget },
    { 0x148b, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseMultipleListTargets },
    { 0x1494, Ov002_ResolveBlindDestruction, Ov002_FitsSlotBlindDestruction, 0, 0, 0 },
    { 0x14ac, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotTargetableOpposingMonster, 0, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x14b2, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWhileSameEquipAttached, 0, 0 },
    { 0x14b4, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotSetCard, 0, 0, 0 },
    { 0x14bb, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x14c0, Ov002_ResolveLifeAbsorbingMachine, 0, Ov002_CanActivateLifeAbsorbingMachine, 0, 0 },
    { 0x14c4, Ov002_ResolveMarkPlayerThenSearchDeck, 0, Ov002_CanActivateWithCardsInOwnDeck, Ov002_StartOptionalActivation, 0 },
    { 0x14c6, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x14c9, Ov002_ResolveReturnTargetToHandOrDeck, Ov002_FitsSlotFaceUpMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseOptionalSecondFieldTarget },
    { 0x14cc, Ov002_ResolveApplyBattleEffectOnEvent13, 0, Ov002_CanActivateBattleAgainstStoredType, 0, Ov002_ChooseMonsterTypeExceptEvent13 },
    { 0x14cd, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x14ce, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x14ed, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x14ef, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseListTarget },
    { 0x14f1, Ov002_ResolveReturnAttackerToHand, 0, 0, 0, 0 },
    { 0x14fb, Ov002_ResolveFiberJar, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x14fc, Ov002_ResolveLinkTargetToActiveMonster, Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0, 0, Ov002_ChooseFieldTarget },
    { 0x14fd, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x14fe, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x14ff, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1500, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1501, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1502, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1503, Ov002_ResolveSpiritReturnOrEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateSpiritReturnOrEffect, Ov002_StartSpiritReturnOrEffect, Ov002_ChooseSpiritFieldTarget },
    { 0x1504, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1505, Ov002_ResolveSpiritReturnOrEffect, 0, 0, 0, 0 },
    { 0x1506, Ov002_ResolveSpiritReturnOrEffect, 0, Ov002_CanActivateSpiritReturnOrEffect, 0, 0 },
    { 0x150d, Ov002_ResolveDiscardChosenOpponentCard, 0, 0, 0, Ov002_ChooseOpponent },
    { 0x1514, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestructibleCardTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1519, Ov002_ResolveOminousFortunetelling, 0, Ov002_CanActivateWithCardsInOpposingHand, 0, 0 },
    { 0x151a, Ov002_ResolveSpiritsInvitation, 0, Ov002_CanActivateSpiritsInvitation, 0, 0 },
    { 0x1520, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { 0x1522, Ov002_ResolveReviveOrSendChosenDeckKind, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x1524, Ov002_ResolveDestroyBattleDefender, 0, Ov002_CanActivateAgainstFaceDownDefender, 0, 0 },
    { 0x1525, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1526, Ov002_ResolveSpiritReturnOrEffect, Ov002_FitsSlotOtherFaceUpMonster, Ov002_CanActivateSpiritReturnOrEffect, 0, 0 },
    { 0x1527, Ov002_ResolveApplyEffectToSelf, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x152a, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x152b, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x152d, Ov002_ResolveApplySelfBattleEffect, 0, Ov002_CanActivateAttackedFaceDownDefender, 0, 0 },
    { 0x152e, Ov002_ResolveGuardianSphinx, Ov002_FitsSlotGuardianSphinx, 0, 0, 0 },
    { 0x1530, Ov002_ResolveDiceDuelDamage, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1531, Ov002_ResolveSendDeckChoiceToGrave, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x1532, Ov002_ResolveDonZaloog, 0, 0, Ov002_StartOfferEffectModesAndActivate, 0 },
    { 0x1533, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1534, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, 0, Ov002_ChooseListTarget },
    { 0x1535, Ov002_ResolveRevealHiddenCards, Ov002_FitsSlotOpposingSetSpellTrap, 0, 0, 0 },
    { 0x1539, Ov002_ResolveMirageOfNightmare, 0, Ov002_CanActivateMirageOfNightmare, 0, 0 },
    { 0x153f, Ov002_ResolveOrdealOfATraveler, 0, Ov002_CanActivateOrdealOfATraveler, Ov002_StartOptionalActivation, 0 },
    { 0x1540, Ov002_ResolveDestroyByExtremeStat, Ov002_FitsSlotFaceUpMonsterByStoredAttack, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1545, Ov002_ResolveNeedleWall, Ov002_FitsSlotDestroyOpposingMonsters, 0, 0, 0 },
    { 0x154b, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingMonsters, 0, 0, 0 },
    { 0x154d, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1563, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1564, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x156a, Ov002_ResolveReviveCompleteMaterialGroup, 0, Ov002_CanActivateSummonTwoFromList, Ov002_StartOptionalLifePointCost, Ov002_ChooseMultipleListTargets },
    { 0x1574, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1578, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x157b, Ov002_ResolveApplyKindThreeToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1585, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1586, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1587, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x158b, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x158d, Ov002_ResolveChangeFittingTargetPosition, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateGravekeepersAssailant, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x158e, Ov002_ResolveRevealTargetBriefly, Ov002_FitsSlotTargetOpposingSetCard, 0, 0, Ov002_ChooseFieldTarget },
    { 0x158f, Ov002_ResolveReturnOpponentGraveCopyToDeck, 0, Ov002_CanActivateEnemyOwnedMonsterToGrave, Ov002_StartOptionalActivation, 0 },
    { 0x1590, Ov002_ResolveChooseDeckTopOrHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1592, Ov002_ResolveReturnOpponentGraveCopyToDeck, 0, Ov002_CanActivateFaceUpAttackEnemyToGrave, Ov002_StartOptionalActivation, 0 },
    { 0x1593, Ov002_ResolveChooseDeckTopOrHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1595, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1596, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x1598, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x159b, Ov002_ResolveLifePointChanges, 0, 0, Ov002_StartDarkRoomOfNightmare, 0 },
    { 0x15b6, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateSummonWithNamedAlly, Ov002_StartOptionalActivation, 0 },
    { 0x15b9, Ov002_ResolveMillOneOpponentCard, 0, 0, 0, 0 },
    { 0x15d0, Ov002_ResolveDiscardOrSummonFromHand, 0, Ov002_CanActivateDamageOrHandSummon, Ov002_StartOptionalHandSummonExceptDamage, 0 },
    { 0x15d1, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x15d4, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x15d5, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateSpecialSummonWithFreeZone, 0, 0 },
    { 0x15d6, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap, 0, 0, Ov002_ChooseFieldTarget },
    { 0x15d7, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroySetSpellTrap, 0, 0, Ov002_ChooseFieldTarget },
    { 0x15d9, Ov002_ResolveApplyPlayerEffectWithCopy, 0, 0, 0, 0 },
    { 0x15dc, Ov002_ResolveDrawThenReturnHandCard, 0, Ov002_CanActivateOnOpposingBattleLoss, 0, 0 },
    { 0x15dd, Ov002_ResolveRemoveChosenGraveCopies, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x15de, Ov002_ResolveDiscardDeclaredNameOrRandom, 0, Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseDeclaredCardName },
    { 0x15e0, Ov002_ResolveDestroyBattleDefender, 0, Ov002_CanActivateAgainstFaceDownDefender, 0, 0 },
    { 0x160e, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOpposingFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1612, Ov002_ResolveApprenticeMagician, Ov002_FitsSlotSpellCounterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1613, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x1617, Ov002_ResolveAddOneSelfCounter, 0, 0, 0, 0 },
    { 0x1618, Ov002_ResolveAddCountersToFittingSlots, Ov002_FitsSlotSpellCounterCapacity, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x161d, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x161e, Ov002_ResolveCliffTheTrapRemover, Ov002_FitsSlotDestroyOtherSpellTrap, Ov002_CanActivateWithoutSlotCheck, Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { 0x161f, Ov002_ResolveExcavateDeckForSpellTrap, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1623, Ov002_ResolveReturnChosenSlotsToHand, Ov002_FitsSlotTargetableMonster, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseTwoOpposingAndOneOwn },
    { 0x1628, Ov002_ResolveSenriEye, 0, Ov002_CanActivateWithCardsInOpposingDeck, Ov002_StartOptionalLifePointCost, 0 },
    { 0x1637, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x163f, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1641, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateShinatoKingOfAHigherPlane, 0, 0 },
    { 0x1643, Ov002_ResolveRemoveActiveSelfFromPlay, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1644, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1645, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1647, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x164a, Ov002_ResolveEquipGraveTargetToSelf, Ov002_FitsSlotOwnFaceUpMonsterByRule, Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x164d, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { 0x1656, Ov002_ResolveDarkScorpionChickTheYellow, Ov002_FitsSlotDarkScorpionChickTheYellow, Ov002_CanActivateWithoutSlotCheck, Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { 0x1657, Ov002_ResolveRemoveBothBattleMonsters, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x1662, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x167c, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestructibleCardTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1685, Ov002_ResolveDarkScorpionGorgTheStrong, Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateWithoutSlotCheck, Ov002_StartOfferEffectModesAndActivate, Ov002_ChooseFieldTargetForOptionOne },
    { 0x1686, Ov002_ResolveDarkScorpionMeanaeTheThorn, 0, 0, Ov002_StartOfferEffectModesAndActivate, 0 },
    { 0x1689, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x168b, Ov002_ResolveRandomOpponentDiscard, 0, 0, 0, 0 },
    { 0x1690, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpTargetByCardRule, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1694, Ov002_ResolveSpiritReturnOrEffect, Ov002_FitsSlotTurnMonsterFaceDown, Ov002_CanActivateSpiritReturnOrEffect, 0, Ov002_ChooseSpiritFieldTarget },
    { 0x169a, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x169f, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithCardsInOwnDeck, Ov002_StartOptionalActivation, 0 },
    { 0x16ab, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingCardTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x16b8, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotTrapOrSetDestruction, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x16ba, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x16bb, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithCardsInOwnDeck, Ov002_StartOptionalActivation, 0 },
    { 0x16bc, Ov002_ResolveEquipGraveTargetToSelf, Ov002_FitsSlotOwnFaceUpMonsterByRule, Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x16bd, Ov002_ResolveSasukeSamurai3, 0, 0, 0, 0 },
    { 0x16c1, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithListableHandEntry, Ov002_StartOptionalShowHandCardAndReturn, 0 },
    { 0x16c2, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseListTarget },
    { 0x16c5, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { 0x16c6, Ov002_ResolveSkipOpponentDraw, 0, Ov002_CanActivateOnOpposingBattleDestruction, 0, 0 },
    { 0x16cb, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttack, Ov002_StartOptionalExtraAttack, 0 },
    { 0x16cd, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawUnlessOpponentBlocks, Ov002_StartHeartOfTheUnderdog, 0 },
    { 0x16d0, Ov002_ResolveStumbling, 0, 0, 0, 0 },
    { 0x16d5, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard, Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { 0x16da, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x16de, Ov002_ResolveTowerOfBabel, 0, 0, 0, 0 },
    { 0x16f7, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x16f8, Ov002_ResolveRecoverGraveTargets, 0, 0, Ov002_StartDarkMagicianOfChaos, Ov002_ChooseListTarget },
    { 0x16fa, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x16fb, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x16fd, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x16fe, Ov002_ResolveAddUncappedSelfCounter, 0, 0, 0, 0 },
    { 0x1700, Ov002_ResolveReturnOrTurnMarkedSlot, 0, 0, 0, 0 },
    { 0x1703, Ov002_ResolveReturnOrTurnMarkedSlot, 0, 0, 0, 0 },
    { 0x1704, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateOnInsectBattleLoss, 0, 0 },
    { 0x170b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x170c, Ov002_ResolveAddDeckChoiceToHand, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x170d, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { 0x170e, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { 0x171e, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotBattleDamageEventMonster, 0, 0, 0 },
    { 0x1720, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x172a, Ov002_ResolveSetTargetFaceDownDefence, Ov002_FitsSlotOpposingFaceUpNonTokenTarget, Ov002_CanActivateOpposingMonsterToGrave, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x172b, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { 0x172c, Ov002_ResolveRemoveBothBattleMonsters, 0, 0, 0, 0 },
    { 0x172d, Ov002_ResolveApplyOpposingPlayerEffectByTurn, 0, 0, 0, 0 },
    { 0x1737, Ov002_ResolveApplyDieRollTimes200, 0, 0, 0, 0 },
    { 0x1738, Ov002_ResolveDangerousMachineTYPE6, 0, 0, 0, 0 },
    { 0x1740, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1744, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x1745, Ov002_ResolveEquipGraveTargetToSelf, Ov002_FitsSlotOwnFaceUpMonsterByRule, Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x1746, Ov002_ResolveReviveOrSendChosenDeckKind, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x1749, Ov002_ResolveReturnOrTurnMarkedSlot, 0, 0, 0, 0 },
    { 0x174a, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x174b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x174d, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1752, Ov002_ResolveDestroyDefenderWithFlagOverride, 0, Ov002_CanActivateAgainstHighDefence, 0, 0 },
    { 0x1756, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1757, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x175d, Ov002_ResolveWeaponChange, Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0, Ov002_StartOptionalLifePointCost, Ov002_ChooseFieldTarget },
    { 0x1762, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x176c, Ov002_ResolveDiscardWithPandemonium, 0, 0, 0, 0 },
    { 0x1770, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1771, Ov002_ResolveSkullDescoveryKnight, 0, Ov002_CanActivateSkullDescoveryKnight, Ov002_StartSkullDescoveryKnight, 0 },
    { 0x1788, Ov002_ResolveReviveEligibleGroupMembers, 0, Ov002_CanActivateSpecialSummonFromList, Ov002_StartOptionalActivation, Ov002_ChooseMultipleListTargets },
    { 0x178a, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x178c, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x178d, Ov002_ResolveShuffleRandomHandCardIntoDeck, 0, Ov002_CanActivateBattleGraveWithEnemyHand, 0, 0 },
    { 0x178e, Ov002_ResolveSetTargetFaceDownDefence, Ov002_FitsSlotFaceUpTargetWithDifferentId, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x1791, Ov002_ResolvePlaceGraveCopyInPositionOne, 0, Ov002_CanActivateSummonAfterEnemyGraveEvent, Ov002_StartOptionalActivation, 0 },
    { 0x1792, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x1795, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseOptionalListTarget },
    { 0x179a, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x17a4, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x17af, Ov002_ResolveTheFirstSarcophagus, 0, Ov002_CanActivateTheFirstSarcophagus, Ov002_StartSendSarcophagusSet, 0 },
    { 0x17b2, Ov002_ResolveHumanWaveTactics, 0, Ov002_CanActivateHumanWaveTactics, 0, 0 },
    { 0x17b5, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotBattleDamageEventMonster, 0, 0, 0 },
    { 0x17b6, Ov002_ResolveSwitchFittingPositions, Ov002_FitsSlotFaceUpGroupEffect, 0, 0, 0 },
    { 0x17bc, Ov002_ResolveRemoveFittingSlotsOrBurySelf, 0, Ov002_CanActivateWithSlotFlag16Or17, 0, 0 },
    { 0x17c7, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateBattleGraveWithFlag14, 0, 0 },
    { 0x17c8, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateBattleGraveWithFlag14, 0, 0 },
    { 0x17c9, Ov002_ResolveApplyEffectToSelf, 0, 0, Ov002_StartOptionalLifePointCost, 0 },
    { 0x17d1, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear, Ov002_StartOptionalLevelUp, 0 },
    { 0x17d2, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { 0x17d3, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { 0x17d5, Ov002_ResolveSummonFromListOrDraw, 0, Ov002_CanActivateLevelUpOrDraw, Ov002_StartLevelUpOnEventsTwoOrFive, 0 },
    { 0x17d7, Ov002_ResolveLevelUpOrDestroyDefender, 0, Ov002_CanActivateLevelUpOrHitSetDefender, Ov002_StartLevelUpOnEventsTwoOrFive, 0 },
    { 0x17d8, Ov002_ResolveLevelUpOrDestroyDefender, 0, Ov002_CanActivateLevelUpOrHitSetDefender, Ov002_StartLevelUpOnEventsTwoOrFive, 0 },
    { 0x17d9, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSendSelfToLevelUp, Ov002_StartOptionalLevelUp, 0 },
    { 0x17da, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { 0x17df, Ov002_ResolveDestroyBattleDefender, 0, Ov002_CanActivateAgainstFaceUpDefender, 0, 0 },
    { 0x17e0, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x17e2, Ov002_ResolveDestroySelectedSlots, Ov002_FitsSlotDestroyOtherSpellTrap, 0, Ov002_StartOptionalActivation, Ov002_ChooseOptionalDistinctTargets },
    { 0x17e3, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithWind, Ov002_StartOptionalExtraAttack, 0 },
    { 0x17ea, Ov002_ResolveDestroySelectedSlots, Ov002_FitsSlotDestroyMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseDistinctFieldTargets },
    { 0x17ec, Ov002_ResolveReturnChosenSlotsToHand, Ov002_FitsSlotMonsterTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseOptionalDistinctTargets },
    { 0x17ee, Ov002_ResolveBlockSelectedZones, 0, Ov002_CanActivateOjamaKing, 0, Ov002_ChooseOjamaKing },
    { 0x17f8, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateWithHandAndSummonPermission, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x1802, Ov002_ResolveGreed, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1807, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x180b, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x180c, Ov002_ResolveSearchDeckWithAutoSelection, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x1812, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear, Ov002_StartOptionalLevelUp, 0 },
    { 0x1814, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSilentSwordsmanLV5, Ov002_StartOptionalLevelUp, 0 },
    { 0x1817, Ov002_ResolveSilentMagicianLV4, 0, Ov002_CanActivateSilentMagicianLV4, Ov002_StartSilentMagicianLV4, 0 },
    { 0x1822, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear, Ov002_StartOptionalLevelUp, 0 },
    { 0x1823, Ov002_ResolveMysticSwordsmanLV6, 0, Ov002_CanActivateAgainstFaceDownDefender, 0, 0 },
    { 0x1826, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithWind, Ov002_StartOptionalExtraAttack, 0 },
    { 0x1829, Ov002_ResolveSasukeSamurai4, 0, 0, 0, 0 },
    { 0x182d, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x182e, Ov002_ResolveThestalosTheFirestormMonarch, 0, Ov002_CanActivateWithCardsInOpposingHand, 0, 0 },
    { 0x1835, Ov002_ResolveDestroySameSourceCopy, 0, 0, 0, 0 },
    { 0x1837, Ov002_ResolveRemoveOneSelfCounter, 0, 0, 0, 0 },
    { 0x1839, Ov002_ResolveDrawPlusFaceUpCopies, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x183c, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateRemoveFromOpposingGrave, Ov002_StartOptionalActivation, Ov002_ChooseGraveRemovalTargets },
    { 0x183f, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroySpellTrapTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x185c, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyAllOtherSpellTraps, 0, 0, 0 },
    { 0x185e, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithSlotFlagsClear, Ov002_StartOptionalLevelUp, 0 },
    { 0x185f, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSetCard, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1861, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithWind, Ov002_StartOptionalExtraAttack, 0 },
    { 0x1862, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1864, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateOnSummonWithListMinimum, Ov002_StartOptionalActivation, Ov002_ChooseMultipleListTargets },
    { 0x1866, Ov002_ResolveTurnBattlePartnerToDefence, 0, 0, 0, 0 },
    { 0x1868, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x186b, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x186e, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1875, Ov002_ResolveApplySelfSlotEffect, 0, 0, 0, 0 },
    { 0x1877, Ov002_ResolveEquipAndTakeControlOrChangeLife, Ov002_FitsSlotEquipTarget, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseEquipTargetIfSourcePresent },
    { 0x187b, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x187d, Ov002_ResolveDrawThenDiscard, 0, 0, 0, 0 },
    { 0x187f, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateWithListableCard, 0, Ov002_ChooseListTarget },
    { 0x1891, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x189e, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateHandSummonWithOneOrFewer, Ov002_StartOptionalSummonFromHand, 0 },
    { 0x189f, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x18ae, Ov002_ResolveApplySelfSlotEffect, 0, Ov002_CanActivateEnemyOwnedMonsterToGrave, 0, 0 },
    { 0x18b2, Ov002_ResolveSendHandCardsBySideFlags, 0, 0, 0, 0 },
    { 0x18b5, Ov002_ResolveSwapSelectedControl, Ov002_FitsSlotExchangeControl, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x18b6, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x18ba, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x18bb, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x18be, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyDefenceMonster, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTarget },
    { 0x18bf, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c0, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c1, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c2, Ov002_ResolveLinkAndTakeControl, Ov002_FitsSlotTakeControlByAttribute, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseFieldTargetIfSourcePresent },
    { 0x18c8, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x18d0, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x18d7, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x18e0, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOtherSpellTrap, Ov002_CanActivateRemoveFromOwnGrave, Ov002_StartOptionalRemoveGraveSelection, 0 },
    { 0x18e6, Ov002_ResolveApplyPlayerEffectWithCopy, 0, 0, 0, 0 },
    { 0x18f3, Ov002_ResolveDestroyDefenderWithFlagOverride, 0, Ov002_CanActivateAgainstFaceUpDefender, 0, 0 },
    { 0x18f8, Ov002_ResolveAddUncappedSelfCounter, 0, Ov002_CanActivateInDefencePosition, 0, 0 },
    { 0x18f9, Ov002_ResolveDrawCards, 0, Ov002_CanActivateElementalHeroBubbleman, Ov002_StartOptionalActivation, 0 },
    { 0x1900, Ov002_ResolveTurnSelfToDefence, 0, 0, 0, 0 },
    { 0x190a, Ov002_ResolveSummonOrBranchByStoredType, Ov002_FitsSlotDestroyOpposingCardTarget, Ov002_CanActivateWithoutSlotCheck, Ov002_StartConsumePlayerEffectValue, Ov002_ChooseFieldOrSummonListTarget },
    { 0x1911, Ov002_ResolveDestroySelfOrDraw, 0, Ov002_CanActivateEndPhaseWithHand, 0, 0 },
    { 0x1913, Ov002_ResolveRemoveOneSelfCounter, 0, 0, 0, 0 },
    { 0x1918, Ov002_ResolveDesFrog, 0, Ov002_CanActivateDesFrog, Ov002_StartOptionalActivation, 0 },
    { 0x191d, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1931, Ov002_ResolvePrepareToStrikeBack, 0, Ov002_CanActivateOnAttackOfFaceUpDefender, 0, 0 },
    { 0x1938, Ov002_ResolveEquipListChoiceToSelectedSlot, Ov002_FitsSlotOwnFaceUpMonsterByRule, Ov002_CanActivateEquipFromList, Ov002_StartOptionalActivation, 0 },
    { 0x193b, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x1943, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x194f, Ov002_ResolveSummonDeckChoiceByPosition, 0, Ov002_CanActivateOpposingMonsterToGrave, Ov002_StartOptionalSpecialSummon, 0 },
    { 0x1954, Ov002_ResolveSwitchTargetOnFlagTwo, 0, Ov002_CanActivateOnNonDirectAttack, Ov002_StartOptionalActivation, Ov002_ChooseStoreDefenderCopy },
    { 0x1962, Ov002_ResolveRemoveOneSelfCounter, 0, 0, 0, 0 },
    { 0x1963, Ov002_ResolveDestroyBattleDefender, 0, Ov002_CanActivateAgainstLowLevelDefender, 0, 0 },
    { 0x1967, Ov002_ResolveDiscardOneOwnCard, 0, Ov002_CanActivateWithOtherHandCard, Ov002_StartOptionalActivation, 0 },
    { 0x1971, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x1972, Ov002_ResolveSummonFilteredDeckChoice, 0, Ov002_CanActivatePlayOrSummonWithSlotMark, Ov002_StartOptionalActivation, 0 },
    { 0x197c, Ov002_ResolveRecoverGraveTargets, 0, 0, Ov002_StartOptionalAfterCardChecks, Ov002_ChooseListTarget },
    { 0x197d, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, Ov002_CanActivateWithoutSlotCheck, 0, Ov002_ChooseAttribute },
    { 0x1987, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x1996, Ov002_ResolveWhiteHornsD, 0, Ov002_CanActivateRemoveFromOpposingGrave, 0, Ov002_ChooseGraveRemovalTargets },
    { 0x19a4, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOpposingMonsterToGrave, 0, 0 },
    { 0x19a5, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateSpecialSummonWithFreeZone, 0, 0 },
    { 0x19a6, Ov002_ResolveDestroyMarkedSlot, 0, 0, 0, 0 },
    { 0x19a7, Ov002_ResolveSummonMoreCopiesFromDeck, 0, Ov002_CanActivateSummonWithNonemptyDeck, Ov002_StartOptionalActivation, 0 },
    { 0x19bd, Ov002_ResolveAttachOrDestroyEquippedMonster, 0, Ov002_CanActivateDefenceBattleOrTurnMark, 0, 0 },
    { 0x19bf, Ov002_ResolveLoseCounterOnCoinResult, 0, 0, 0, 0 },
    { 0x19c0, Ov002_ResolveGiveControlOrRemoveGraveCards, 0, Ov002_CanActivateEndPhaseGraveRemoval, 0, Ov002_ChooseOpponentPicksOwnGraveOnEventFive },
    { 0x19c2, Ov002_ResolvePickAttributesOrDestroyDefender, 0, Ov002_CanActivateBattleByAttributeMask, 0, 0 },
    { 0x19c6, Ov002_ResolveTurnSelfToDefence, 0, 0, 0, 0 },
    { 0x19c7, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x19ca, Ov002_ResolveMillOpponentDeck, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x19cd, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x19ce, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x19cf, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x19d0, Ov002_ResolveMillOpponentIfActive, 0, 0, 0, 0 },
    { 0x19d3, Ov002_ResolveChooseEffectByGraveCount, 0, Ov002_CanActivateSummonOrMarkedBattleEffect, Ov002_StartOptionalExtraAttackOnBattleDamage, 0 },
    { 0x19d4, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttack, Ov002_StartOptionalExtraAttack, 0 },
    { 0x19ef, Ov002_ResolveElementalHeroErikshieler, 0, Ov002_CanActivateElementalHeroErikshieler, 0, 0 },
    { 0x19f0, Ov002_ResolveChangeLifePointsIfActive, 0, 0, 0, 0 },
    { 0x19f1, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpTargetByCardRule, 0, Ov002_StartOptionalActivation, Ov002_ChooseFieldTarget },
    { 0x19f4, Ov002_ResolveDestroyThenPlaceListChoice, Ov002_FitsSlotDestroyOpposingMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1a03, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, Ov002_StartOptionalActivation, Ov002_ChooseListTarget },
    { 0x1a05, Ov002_ResolveDestinyHeroDreadmaster, 0, 0, 0, 0 },
    { 0x1a0a, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyFaceUpSpell, 0, 0, 0 },
    { 0x1a0c, Ov002_ResolveAddUncappedSelfCounter, 0, 0, 0, 0 },
    { 0x1a1b, Ov002_ResolveApplyOpponentEffectWithValue, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1a1c, Ov002_ResolveMarkSelfDestroyOrSummon, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap, Ov002_CanActivateOnOpposingBattleDestruction, Ov002_StartMarkSelfDestroyOrSummon, Ov002_ChooseFieldTargetForOptionTwo },
    { 0x1a1d, Ov002_ResolveDivideCounterOrMarkSelf, 0, Ov002_CanActivateWithSlotCounter, 0, 0 },
    { 0x1a1f, Ov002_ResolveSendSelfToGraveOrDraw, 0, Ov002_CanActivateEndPhaseWithSlotEffect, 0, 0 },
    { 0x1a20, Ov002_ResolveSendActiveSelfToGrave, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1a21, Ov002_ResolveSendActiveSelfToGrave, 0, Ov002_CanActivateWithSourceSlotEffect, 0, 0 },
    { 0x1a22, Ov002_ResolveDrawIfActive, 0, 0, 0, 0 },
    { 0x1a23, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMonsterToGraveByBattle, 0, 0 },
    { 0x1a26, Ov002_ResolveRecoverRemovedTargets, 0, Ov002_CanActivateWithTwoListableCards, 0, Ov002_ChooseMultipleListTargets },
    { 0x1a28, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOpposingAffectedCard, 0, Ov002_StartOptionalAfterCardChecks, 0 },
    { 0x1a29, Ov002_ResolveApplyOpponentEffectWithValue, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1a2a, Ov002_ResolveApplyOpponentEffectWithValue, 0, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x1a30, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotOtherSpellTrap, Ov002_CanActivateWithSlotCounter, 0, 0 },
    { 0x1a37, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateSpecialSummonWithFreeZone, 0, 0 },
    { 0x1a40, Ov002_ResolveChangeLifePointsIfActive, 0, 0, 0, 0 },
    { 0x1a4e, Ov002_ResolveChimeratechOverdragon, Ov002_FitsSlotOtherOwnAffectedCard, 0, 0, 0 },
    { 0x1a50, Ov002_ResolveSummonHandCopyOrRevealHand, 0, 0, Ov002_StartOptionalSpecialSummon, 0 },
    { 0x1a51, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1a52, Ov002_ResolveTurnSelfToDefence, 0, Ov002_CanActivateInAttackPosition, Ov002_StartOptionalActivation, 0 },
    { 0x1a58, Ov002_ResolvePlaceGraveCopyInPositionOne, 0, Ov002_CanActivateOncePerTurn, Ov002_StartOptionalGraveSummonAndMarkUse, 0 },
    { 0x1a59, Ov002_ResolveRecoverLocatedGraveCopy, 0, 0, Ov002_StartOptionalActivation, 0 },
    { 0x1a63, Ov002_ResolveDrawAfterActivationRecheck, 0, Ov002_CanActivateInDefencePosition, 0, 0 },
    { 0x1a65, Ov002_ResolveHalveOpponentLifeRoundedUp, 0, Ov002_CanActivateWithCurrentTurnSlotEffect, 0, 0 },
    { 0x1a69, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1a6d, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1a6e, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1a6f, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1a78, Ov002_ResolveTurnSelfToDefence, 0, Ov002_CanActivateInAttackPosition, 0, 0 },
    { 0x1a7a, Ov002_ResolveRemoveSelfKeepingEffects, 0, 0, 0, 0 },
    { 0x1a7e, Ov002_ResolveDelayedFusionFromDeck, 0, Ov002_CanActivateFutureFusion, 0, 0 },
    { 0x1a80, Ov002_ResolveElementalHeroAirman, Ov002_FitsSlotOtherSpellTrap, Ov002_CanActivateWithoutSlotCheck, Ov002_StartOfferEffectModesAndActivate, 0 },
    { 0x1a90, Ov002_ResolveAddTargetCounterByEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget, Ov002_CanActivateWithoutSlotCheck, Ov002_StartCheckSourceAndQueueActivation, Ov002_ChooseFieldTarget },
    { 0x1a92, Ov002_ResolveAddSelfCounterByEffect, 0, 0, 0, 0 },
    { 0x1a93, Ov002_ResolveGrantSelfExtraAttack, 0, Ov002_CanActivateExtraAttackWithSlotMark, Ov002_StartOptionalExtraAttack, 0 },
    { 0x1a95, Ov002_ResolveReviveRecordedMonsterWithEffect, 0, Ov002_CanActivateSummonStoredGraveCopy, 0, 0 },
    { 0x1a97, Ov002_ResolveMarkPlayerThenSearchDeck, 0, Ov002_CanActivateWithCardsInOwnDeck, Ov002_StartOptionalActivation, 0 },
    { 0x1a9e, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroySpellTrapTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1a9f, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOtherSpellTrap, 0, 0, 0 },
    { 0x1aae, Ov002_ResolveEquipGraveMonsterWithLink13, 0, 0, 0, Ov002_ChooseListTarget },
    { 0x1aaf, Ov002_ResolveEquipGraveMonsterWithLink13, 0, 0, 0, Ov002_ChooseListTarget },
    { 0x1ab0, Ov002_ResolveCyberdarkKeel, 0, Ov002_CanActivateCyberdarkKeel, 0, Ov002_ChooseCyberdarkKeel },
    { 0x1ab1, Ov002_ResolveEquipGraveMonsterWithLink13, 0, 0, 0, Ov002_ChooseListTarget },
    { 0x1ab9, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingSpellTrapTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1abc, Ov002_ResolveAncientGearFist, 0, Ov002_CanActivateAgainstOtherCombatant, 0, 0 },
    { 0x1aca, Ov002_ResolveSetOrCopyAttackerStats, 0, Ov002_CanActivateEnemyMainPhaseTrapMonster, 0, 0 },
    { 0x1ad6, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSendSelfWithCapture, Ov002_StartOptionalLevelUp, 0 },
    { 0x1ad7, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSendSelfWithCapture, Ov002_StartOptionalLevelUp, 0 },
    { 0x1adc, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { 0x1add, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateLevelUpWithTurnMark, Ov002_StartOptionalLevelUp, 0 },
    { 0x1ae0, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1ae9, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1aea, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingCardTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x1b1a, Ov002_ResolveDrawCards, 0, 0, 0, 0 },
    { 0x1b1c, Ov002_ResolveLightLaser, 0, Ov002_CanActivateAgainstOtherCombatant, 0, 0 },
    { 0x1b2d, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b4c, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1b4d, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1b4e, Ov002_ResolveReturnActiveSelfToDeck, 0, Ov002_CanActivateNeosFusionReturn, Ov002_StartNeosFusionReturn, 0 },
    { 0x1b4f, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { 0x1b7f, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOnOpposingBattleDestruction, 0, 0 },
};
