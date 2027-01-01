/* gOv002_Category0Effects: the effects of Spell and Trap Cards that are played.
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

extern CardFunction Ov002_FitsSlotStopDefense;
extern CardFunction Ov002_FitsSlotTwoProngedAttack;
extern CardFunction Ov002_FitsSlotMysticBox;
extern CardFunction Ov002_FitsSlotXingZhenHu;
extern CardFunction Ov002_FitsSlotAcidTrapHole;
extern CardFunction Ov002_FitsSlotWidespreadRuin;
extern CardFunction Ov002_FitsSlotLowAtkSummonOrMachine;
extern CardFunction Ov002_FitsSlotMagicalArmShield;
extern CardFunction Ov002_FitsSlotFissure;
extern CardFunction Ov002_FitsSlotTargetableOpposingFaceUp;
extern CardFunction Ov002_FitsSlotSummonTrapStatThreshold;
extern CardFunction Ov002_FitsSlotBlockAttack;
extern CardFunction Ov002_FitsSlotTailorOfTheFickle;
extern CardFunction Ov002_FitsSlotFaceDownMonster;
extern CardFunction Ov002_FitsSlotNoblemanOfExtermination;
extern CardFunction Ov002_FitsSlotFaceUpTributeForSummon;
extern CardFunction Ov002_FitsSlotMagicalHats;
extern CardFunction Ov002_FitsSlotDestroyFaceUpMonsterTarget;
extern CardFunction Ov002_FitsSlotTargetableFaceUpMonster;
extern CardFunction Ov002_FitsSlotShift;
extern CardFunction Ov002_FitsSlotMaskOfDispel;
extern CardFunction Ov002_FitsSlotDeFusion;
extern CardFunction Ov002_FitsSlotDimensionhole;
extern CardFunction Ov002_FitsSlotShadowOfEyes;
extern CardFunction Ov002_FitsSlotForDarkScorpionDestruction;
extern CardFunction Ov002_FitsSlotDarkSpiritOfTheSilent;
extern CardFunction Ov002_FitsSlotSkullLair;
extern CardFunction Ov002_FitsSlotSpiritualism;
extern CardFunction Ov002_FitsSlotBaitDoll;
extern CardFunction Ov002_FitsSlotEnchantedArrow;
extern CardFunction Ov002_FitsSlotAmazonessSpellcaster;
extern CardFunction Ov002_FitsSlotBarkOfDarkRuler;
extern CardFunction Ov002_FitsSlotBurstBreath;
extern CardFunction Ov002_FitsSlotBlastHeldByATribute;
extern CardFunction Ov002_FitsSlotMagicReflector;
extern CardFunction Ov002_FitsSlotOpposingSummonEvent;
extern CardFunction Ov002_FitsSlotAWingbeatOfGiantDragon;
extern CardFunction Ov002_FitsSlotEmergencyProvisions;
extern CardFunction Ov002_FitsSlotEnemyController;
extern CardFunction Ov002_FitsSlotFormationUnion;
extern CardFunction Ov002_FitsSlotSakuretsuArmor;
extern CardFunction Ov002_FitsSlotCorpseOfYataGarasu;
extern CardFunction Ov002_FitsSlotTributeDoll;
extern CardFunction Ov002_FitsSlotChainDisappearance;
extern CardFunction Ov002_FitsSlotOpposingDefenceMonster;
extern CardFunction Ov002_FitsSlotGryphonsFeatherDuster;
extern CardFunction Ov002_FitsSlotAffectedToken;
extern CardFunction Ov002_FitsSlotSmashingGround;
extern CardFunction Ov002_FitsSlotEarthquake;
extern CardFunction Ov002_FitsSlotCard7;
extern CardFunction Ov002_FitsSlotTheLawOfTheNormal;
extern CardFunction Ov002_FitsSlotDeltaAttacker;
extern CardFunction Ov002_FitsSlotDesertSunlight;
extern CardFunction Ov002_FitsSlotHammerShot;
extern CardFunction Ov002_FitsSlotLevelUp;
extern CardFunction Ov002_FitsSlotOwnMonsterTarget;
extern CardFunction Ov002_FitsSlotMaliceDispersion;
extern CardFunction Ov002_FitsSlotSerialSpell;
extern CardFunction Ov002_FitsSlotSpellPurification;
extern CardFunction Ov002_FitsSlotCoveringFire;
extern CardFunction Ov002_FitsSlotOwnersSeal;
extern CardFunction Ov002_FitsSlotSwordsOfConcealingLight;
extern CardFunction Ov002_FitsSlotGiftOfTheMartyr;
extern CardFunction Ov002_FitsSlotMispolymerization;
extern CardFunction Ov002_FitsSlotDoubleSnare;
extern CardFunction Ov002_FitsSlotMindHaxorz;
extern CardFunction Ov002_FitsSlotBubbleShuffle;
extern CardFunction Ov002_FitsSlotSystemDown;
extern CardFunction Ov002_FitsSlotShiensSpy;
extern CardFunction Ov002_FitsSlotDDTrapHole;
extern CardFunction Ov002_FitsSlotOpposingTargetByLevelOrCounter;
extern CardFunction Ov002_FitsSlotSendWithinLevelTwelve;
extern CardFunction Ov002_FitsSlotSendMonsterOrDestroySpellTrap;
extern CardFunction Ov002_FitsSlotTailSwipe;
extern CardFunction Ov002_FitsSlotCounterCleaner;
extern CardFunction Ov002_FitsSlotOtherCardInColumn;
extern CardFunction Ov002_FitsSlotStraightFlush;
extern CardFunction Ov002_FitsSlotJustiBreak;
extern CardFunction Ov002_FitsSlotDCounter;
extern CardFunction Ov002_FitsSlotAddClockCounters;
extern CardFunction Ov002_StartCocoonOfEvolution;
extern CardFunction Ov002_StartDarkMagicCurtain;
extern CardFunction Ov002_StartHornOfHeaven;
extern CardFunction Ov002_StartReturnOfTheDoomed;
extern CardFunction Ov002_StartDiscardHandUnlessCostSkipped;
extern CardFunction Ov002_StartRopeOfLife;
extern CardFunction Ov002_StartEmergencyProvisions;
extern CardFunction Ov002_StartSpellReproduction;
extern CardFunction Ov002_StartDeSpellGermWeapon;
extern CardFunction Ov002_StartCardOfSanctity;
extern CardFunction Ov002_StartReversalQuiz;
extern CardFunction Ov002_StartGatherYourMind;
extern CardFunction Ov002_StartChooseSpellCountersToSpend;
extern CardFunction Ov002_StartCursedSealOfTheForbiddenSpell;
extern CardFunction Ov002_StartMystikWok;
extern CardFunction Ov002_StartWallOfRevealingLight;
extern CardFunction Ov002_StartSerialSpell;
extern CardFunction Ov002_StartElementalBurst;
extern CardFunction Ov002_StartRockBombardment;
extern CardFunction Ov002_StartTranscendentWings;
extern CardFunction Ov002_StartPhantasmalMartyrs;
extern CardFunction Ov002_StartHEROFlash;
extern CardFunction Ov002_StartSendMonstersAndTotalLevels;
extern CardFunction Ov002_StartSurvivalInstinct;
extern CardFunction Ov002_StartMarkUseAndPayLifePoints;
extern CardFunction Ov002_CanActivateLifePointChange;
extern CardFunction Ov002_CanActivateCocoonOfEvolution;
extern CardFunction Ov002_CanActivateElegantEgotist;
extern CardFunction Ov002_CanActivateRiryoku;
extern CardFunction Ov002_CanActivateKunaiWithChain;
extern CardFunction Ov002_CanActivateSummonSheepOrLambTokens;
extern CardFunction Ov002_CanActivateOnThreatToOtherTrap;
extern CardFunction Ov002_CanActivateTimeMachine;
extern CardFunction Ov002_CanActivateTargetAttacker;
extern CardFunction Ov002_CanActivateMultiply;
extern CardFunction Ov002_CanActivateTheFluteOfSummoningDragon;
extern CardFunction Ov002_CanActivateCardDestruction;
extern CardFunction Ov002_CanActivateTragedy;
extern CardFunction Ov002_CanActivateDarkMagicCurtain;
extern CardFunction Ov002_CanActivateMagicalArmShield;
extern CardFunction Ov002_CanActivateNormalOrFlipSummonResponse;
extern CardFunction Ov002_CanActivateTwoProngedAttack;
extern CardFunction Ov002_CanActivateMonsterReborn;
extern CardFunction Ov002_CanActivateWithEnoughCardsToDraw;
extern CardFunction Ov002_CanActivateSoulRelease;
extern CardFunction Ov002_CanActivateWithFreeMonsterZone;
extern CardFunction Ov002_CanActivateSolemnJudgment;
extern CardFunction Ov002_CanActivateHornOfHeaven;
extern CardFunction Ov002_CanActivateShareThePain;
extern CardFunction Ov002_CanActivateCurseOfFiend;
extern CardFunction Ov002_CanActivateFinalDestiny;
extern CardFunction Ov002_CanActivateDarknessApproaches;
extern CardFunction Ov002_CanActivateFairysHandMirror;
extern CardFunction Ov002_CanActivateMichizure;
extern CardFunction Ov002_CanActivateOnOwnCardMovedByOpponent;
extern CardFunction Ov002_CanActivateArmoredGlass;
extern CardFunction Ov002_CanActivateRespondBySpellTrapIcon;
extern CardFunction Ov002_CanActivateOnTakingDamage;
extern CardFunction Ov002_CanActivateForcedRequisition;
extern CardFunction Ov002_CanActivateMinorGoblinOfficial;
extern CardFunction Ov002_CanActivateGamble;
extern CardFunction Ov002_CanActivateWithFiveMonstersInGrave;
extern CardFunction Ov002_CanActivateRevealOrCountEffectMonsters;
extern CardFunction Ov002_CanActivateGraverobber;
extern CardFunction Ov002_CanActivateEarthshaker;
extern CardFunction Ov002_CanActivateDarkSpiritOfTheSilent;
extern CardFunction Ov002_CanActivateSebeksBlessing;
extern CardFunction Ov002_CanActivateExceptSpellTrapTableEvent;
extern CardFunction Ov002_CanActivateInMainPhaseOne;
extern CardFunction Ov002_CanActivateMaskOfWeakness;
extern CardFunction Ov002_CanActivateReturnOfTheDoomed;
extern CardFunction Ov002_CanActivateTornadoWall;
extern CardFunction Ov002_CanActivateTorrentialTribute;
extern CardFunction Ov002_CanActivateMultiplicationOfAnts;
extern CardFunction Ov002_CanActivateDeFusion;
extern CardFunction Ov002_CanActivateColdWave;
extern CardFunction Ov002_CanActivateSpecialSummonByTribute;
extern CardFunction Ov002_CanActivateShadowOfEyes;
extern CardFunction Ov002_CanActivateMonsterRecovery;
extern CardFunction Ov002_CanActivateWithDarkMagician;
extern CardFunction Ov002_CanActivateGroundCollapse;
extern CardFunction Ov002_CanActivateWithEnemyOwnedMonster;
extern CardFunction Ov002_CanActivateWithTwoDarkScorpions;
extern CardFunction Ov002_CanActivateByCopyEffectCount;
extern CardFunction Ov002_CanActivateDestructionOfDestiny;
extern CardFunction Ov002_CanActivateMeteorOfDestruction;
extern CardFunction Ov002_CanActivateWithCardsInBothHands;
extern CardFunction Ov002_CanActivateEmbodimentOfApophis;
extern CardFunction Ov002_CanActivateMakiu;
extern CardFunction Ov002_CanActivateSpiritualEarthArtKurogane;
extern CardFunction Ov002_CanActivateCollectedPower;
extern CardFunction Ov002_CanActivateDealOfPhantom;
extern CardFunction Ov002_CanActivateOnDefenceExceedingAttack;
extern CardFunction Ov002_CanActivateMiracleDig;
extern CardFunction Ov002_CanActivateAmazonessArchers;
extern CardFunction Ov002_CanActivateSummonFromListWithDiscard;
extern CardFunction Ov002_CanActivateDramaticRescue;
extern CardFunction Ov002_CanActivateBarkOfDarkRuler;
extern CardFunction Ov002_CanActivateThePuppetMagicOfDarkRuler;
extern CardFunction Ov002_CanActivateAFeintPlan;
extern CardFunction Ov002_CanActivateAWingbeatOfGiantDragon;
extern CardFunction Ov002_CanActivateDragonsGunfire;
extern CardFunction Ov002_CanActivateDraggedDownIntoTheGrave;
extern CardFunction Ov002_CanActivateSpellReproduction;
extern CardFunction Ov002_CanActivateBlastHeldByATribute;
extern CardFunction Ov002_CanActivateBubbleCrash;
extern CardFunction Ov002_CanActivateNutrientZ;
extern CardFunction Ov002_CanActivateDropOff;
extern CardFunction Ov002_CanActivateFiendComedian;
extern CardFunction Ov002_CanActivateLastTurn;
extern CardFunction Ov002_CanActivateBookOfLife;
extern CardFunction Ov002_CanActivateNeedleCeiling;
extern CardFunction Ov002_CanActivateTrapDustshoot;
extern CardFunction Ov002_CanActivateCardOfSanctity;
extern CardFunction Ov002_CanActivateSpellOfPain;
extern CardFunction Ov002_CanActivateHiddenSoldiers;
extern CardFunction Ov002_CanActivateMonsterRelief;
extern CardFunction Ov002_CanActivateReasoning;
extern CardFunction Ov002_CanActivateRoyalTribute;
extern CardFunction Ov002_CanActivateReversalQuiz;
extern CardFunction Ov002_CanActivateReplyToEffectDamage;
extern CardFunction Ov002_CanActivateNonAggressionArea;
extern CardFunction Ov002_CanActivateRopeOfSpirit;
extern CardFunction Ov002_CanActivateOnOpposingSummonWithSpace;
extern CardFunction Ov002_CanActivateCombinationAttack;
extern CardFunction Ov002_CanActivateSummonByHandEntry;
extern CardFunction Ov002_CanActivateWithThreeSpecificCards;
extern CardFunction Ov002_CanActivateThunderOfRuler;
extern CardFunction Ov002_CanActivateMeteorain;
extern CardFunction Ov002_CanActivatePineappleBlast;
extern CardFunction Ov002_CanActivateSecretBarrel;
extern CardFunction Ov002_CanActivateSummonOnOpposingTurn;
extern CardFunction Ov002_CanActivateFormationUnion;
extern CardFunction Ov002_CanActivateDiffusionWaveMotion;
extern CardFunction Ov002_CanActivateFiendsSanctuary;
extern CardFunction Ov002_CanActivateGatherYourMind;
extern CardFunction Ov002_CanActivateMyBodyAsAShield;
extern CardFunction Ov002_CanActivateMegaTonMagicalCannon;
extern CardFunction Ov002_CanActivateExhaustingSpell;
extern CardFunction Ov002_CanActivateHiddenBookOfSpell;
extern CardFunction Ov002_CanActivateMiracleRestoring;
extern CardFunction Ov002_CanActivateListWithDiscard;
extern CardFunction Ov002_CanActivateSummonWithPlayerMark;
extern CardFunction Ov002_CanActivateContractWithExodia;
extern CardFunction Ov002_CanActivateOjamaTrio;
extern CardFunction Ov002_CanActivateMagicalDimension;
extern CardFunction Ov002_CanActivateJudgmentOfPharaoh;
extern CardFunction Ov002_CanActivateFrozenSoul;
extern CardFunction Ov002_CanActivateWithAllFiveDarkScorpions;
extern CardFunction Ov002_CanActivateDiceReRoll;
extern CardFunction Ov002_CanActivateWithTwoOrMoreListableCards;
extern CardFunction Ov002_CanActivateOjamaDeltaHurricane;
extern CardFunction Ov002_CanActivateChaosEnd;
extern CardFunction Ov002_CanActivateChaosGreed;
extern CardFunction Ov002_CanActivatePrimalSeed;
extern CardFunction Ov002_CanActivateDimensionDistortion;
extern CardFunction Ov002_CanActivateBigBurn;
extern CardFunction Ov002_CanActivateWithRequiredGraveCount;
extern CardFunction Ov002_CanActivateSpatialCollapse;
extern CardFunction Ov002_CanActivateDimensionFusion;
extern CardFunction Ov002_CanActivateFiendsHandMirror;
extern CardFunction Ov002_CanActivateAHeroEmerges;
extern CardFunction Ov002_CanActivateSelfDestructButton;
extern CardFunction Ov002_CanActivateWithUnmarkedNamedDragon;
extern CardFunction Ov002_CanActivateMonsterGate;
extern CardFunction Ov002_CanActivateLightOfJudgment;
extern CardFunction Ov002_CanActivateSolarRay;
extern CardFunction Ov002_CanActivateNinjitsuArtOfTransformation;
extern CardFunction Ov002_CanActivateBeckoningLight;
extern CardFunction Ov002_CanActivateCorpseOfYataGarasu;
extern CardFunction Ov002_CanActivateEarthboundSpiritsInvitation;
extern CardFunction Ov002_CanActivateOrderToCharge;
extern CardFunction Ov002_CanActivateCard7;
extern CardFunction Ov002_CanActivateEnchantingFittingRoom;
extern CardFunction Ov002_CanActivateTheLawOfTheNormal;
extern CardFunction Ov002_CanActivateDoraOfFate;
extern CardFunction Ov002_CanActivateOrderToSmash;
extern CardFunction Ov002_CanActivateInfernoTempest;
extern CardFunction Ov002_CanActivateMindWipe;
extern CardFunction Ov002_CanActivateAbyssalDesignator;
extern CardFunction Ov002_CanActivateLevelUp;
extern CardFunction Ov002_CanActivateTaunt;
extern CardFunction Ov002_CanActivateHeavySlump;
extern CardFunction Ov002_CanActivateCemetaryBomb;
extern CardFunction Ov002_CanActivateTrickysMagic4;
extern CardFunction Ov002_CanActivateMagiciansCircle;
extern CardFunction Ov002_CanActivateMagiciansUnite;
extern CardFunction Ov002_CanActivateSerialSpell;
extern CardFunction Ov002_CanActivateDivineWrath;
extern CardFunction Ov002_CanActivateXingZhenHu;
extern CardFunction Ov002_CanActivateMindHaxorz;
extern CardFunction Ov002_CanActivateFuhRinKaZan;
extern CardFunction Ov002_CanActivateCoveringFire;
extern CardFunction Ov002_CanActivatePenaltyGame;
extern CardFunction Ov002_CanActivateDuringEnemyTurnThroughBattle;
extern CardFunction Ov002_CanActivateGoodGoblinHousekeeping;
extern CardFunction Ov002_CanActivateDDDynamite;
extern CardFunction Ov002_CanActivateElementalBurst;
extern CardFunction Ov002_CanActivateOverpoweringEye;
extern CardFunction Ov002_CanActivateDoubleAttack;
extern CardFunction Ov002_CanActivateSummonAfterOwnBattleLoss;
extern CardFunction Ov002_CanActivateMispolymerization;
extern CardFunction Ov002_CanActivateWithMonsterInHand;
extern CardFunction Ov002_CanActivateRockBombardment;
extern CardFunction Ov002_CanActivateTokenFeastevil;
extern CardFunction Ov002_CanActivateTranscendentWings;
extern CardFunction Ov002_CanActivateBubbleShuffle;
extern CardFunction Ov002_CanActivateSystemDown;
extern CardFunction Ov002_CanActivateDesCroaking;
extern CardFunction Ov002_CanActivatePotOfGenerosity;
extern CardFunction Ov002_CanActivateShiensSpy;
extern CardFunction Ov002_CanActivateSpiritualWindArtMiyabi;
extern CardFunction Ov002_CanActivateMagicalExplosion;
extern CardFunction Ov002_CanActivateDDTrapHole;
extern CardFunction Ov002_CanActivateConscription;
extern CardFunction Ov002_CanActivateTriage;
extern CardFunction Ov002_CanActivateGraveRemovalAtLowLife;
extern CardFunction Ov002_CanActivateLevelModulation;
extern CardFunction Ov002_CanActivateOjamuscle;
extern CardFunction Ov002_CanActivateBondingH2O;
extern CardFunction Ov002_CanActivateChthonianPolymer;
extern CardFunction Ov002_CanActivateChthonianBlast;
extern CardFunction Ov002_CanActivateListSummonWithFlag16Clear;
extern CardFunction Ov002_CanActivateDarkDeal;
extern CardFunction Ov002_CanActivateWithBothDecksNonempty;
extern CardFunction Ov002_CanActivateWithRequiredFaceUpAlly;
extern CardFunction Ov002_CanActivateClayCharge;
extern CardFunction Ov002_CanActivateInfernoRecklessSummon;
extern CardFunction Ov002_CanActivateRingOfDefense;
extern CardFunction Ov002_CanActivateTheGraveOfEnkindling;
extern CardFunction Ov002_CanActivateAncientGearFactory;
extern CardFunction Ov002_CanActivateAncientGearDrill;
extern CardFunction Ov002_CanActivatePhantasmalMartyrs;
extern CardFunction Ov002_CanActivatePhotonGeneratorUnit;
extern CardFunction Ov002_CanActivateWithCard19A7InGrave;
extern CardFunction Ov002_CanActivateDamageCondenser;
extern CardFunction Ov002_CanActivateTreasureMap;
extern CardFunction Ov002_CanActivateHeroSpirit;
extern CardFunction Ov002_CanActivateSuccessProbability0;
extern CardFunction Ov002_CanActivateOptionHunter;
extern CardFunction Ov002_CanActivateMisfortune;
extern CardFunction Ov002_CanActivateGrandConvergence;
extern CardFunction Ov002_CanActivateRRighteousJustice;
extern CardFunction Ov002_CanActivateHEROFlash;
extern CardFunction Ov002_CanActivateDTime;
extern CardFunction Ov002_CanActivateDShield;
extern CardFunction Ov002_CanActivateMacroCosmos;
extern CardFunction Ov002_CanActivateLifeEqualizer;
extern CardFunction Ov002_CanActivateForcedBack;
extern CardFunction Ov002_CanActivateSupercharge;
extern CardFunction Ov002_CanActivateDSpirit;
extern CardFunction Ov002_CanActivateDestinyMirage;
extern CardFunction Ov002_CanActivateSendMonsterAndHitSpellTrap;
extern CardFunction Ov002_CanActivateRoyalWritOfTaxation;
extern CardFunction Ov002_CanActivateHuntingInstinct;
extern CardFunction Ov002_CanActivateVolcanicEruption;
extern CardFunction Ov002_CanActivateSeismicShockwave;
extern CardFunction Ov002_CanActivateFlashOfTheForbiddenSpell;
extern CardFunction Ov002_CanActivateRitualForegone;
extern CardFunction Ov002_CanActivateInstantFusion;
extern CardFunction Ov002_CanActivateLinearAcceleratorCannon;
extern CardFunction Ov002_CanActivateMiraculousRebirth;
extern CardFunction Ov002_CanActivateMysticalWindTyphoon;
extern CardFunction Ov002_CanActivateWithExactlyThreeFits;
extern CardFunction Ov002_CanActivateStraightFlush;
extern CardFunction Ov002_CanActivateJustiBreak;
extern CardFunction Ov002_CanActivateAccumulatedFortune;
extern CardFunction Ov002_CanActivateVanitysCall;
extern CardFunction Ov002_CanActivateBlackHornOfHeaven;
extern CardFunction Ov002_CanActivateBurialFromADifferentDimension;
extern CardFunction Ov002_CanActivateEnemyAttackWithDeck;
extern CardFunction Ov002_CanActivateReturnSoul;
extern CardFunction Ov002_CanActivateDamageReplyWithDeckCheck;
extern CardFunction Ov002_CanActivateOverDestiny;
extern CardFunction Ov002_CanActivateDCounter;
extern CardFunction Ov002_ResolveStopDefense;
extern CardFunction Ov002_ResolveDragonCaptureJar;
extern CardFunction Ov002_ResolveFlipFittingSlots;
extern CardFunction Ov002_ResolveLinkTargetToSource;
extern CardFunction Ov002_ResolveKunaiWithChain;
extern CardFunction Ov002_ResolveVirusDestruction;
extern CardFunction Ov002_ResolveAcidTrapHole;
extern CardFunction Ov002_ResolveReverseTrap;
extern CardFunction Ov002_ResolveTrapProtection;
extern CardFunction Ov002_ResolveContinuousNoOp;
extern CardFunction Ov002_ResolveTimeMachine;
extern CardFunction Ov002_ResolveNegateAttack;
extern CardFunction Ov002_ResolveMultiply;
extern CardFunction Ov002_ResolveLightforceSword;
extern CardFunction Ov002_ResolveTheFluteOfSummoningDragon;
extern CardFunction Ov002_ResolveChainDestruction;
extern CardFunction Ov002_ResolveMesmericControl;
extern CardFunction Ov002_ResolveRollForMonsterStatChange;
extern CardFunction Ov002_ResolveSummonSheepOrLambTokens;
extern CardFunction Ov002_ResolveCardDestruction;
extern CardFunction Ov002_ResolveToggleFirstChoice;
extern CardFunction Ov002_ResolveDarkMagicCurtain;
extern CardFunction Ov002_ResolveMagicalArmShield;
extern CardFunction Ov002_ResolveTwoProngedAttack;
extern CardFunction Ov002_ResolveMonsterReborn;
extern CardFunction Ov002_ResolveTheInexperiencedSpy;
extern CardFunction Ov002_ResolveUltimateOffering;
extern CardFunction Ov002_ResolveAncientTelescope;
extern CardFunction Ov002_ResolveBlockEffectAndApplyFollowUp;
extern CardFunction Ov002_ResolveTheCheerfulCoffin;
extern CardFunction Ov002_ResolveSendMarkedMonstersToGrave;
extern CardFunction Ov002_ResolveSolemnJudgment;
extern CardFunction Ov002_ResolveBlockAttack;
extern CardFunction Ov002_ResolveWaboku;
extern CardFunction Ov002_ResolveShareThePain;
extern CardFunction Ov002_ResolveCurseOfFiend;
extern CardFunction Ov002_ResolveUpstartGoblin;
extern CardFunction Ov002_ResolveDelinquentDuo;
extern CardFunction Ov002_ResolveDarknessApproaches;
extern CardFunction Ov002_ResolveTailorOfTheFickle;
extern CardFunction Ov002_ResolveTheForcefulSentry;
extern CardFunction Ov002_ResolvePainfulChoice;
extern CardFunction Ov002_ResolveRepeatLifeChangePerGraveCopy;
extern CardFunction Ov002_ResolveGamble;
extern CardFunction Ov002_ResolveMajorRiot;
extern CardFunction Ov002_ResolveFlipAndCountEffectMonsters;
extern CardFunction Ov002_ResolveMagicalHats;
extern CardFunction Ov002_ResolveRemoveTargetAndDeckCopies;
extern CardFunction Ov002_ResolveProhibition;
extern CardFunction Ov002_ResolveGraverobber;
extern CardFunction Ov002_ResolveTheEyeOfTruth;
extern CardFunction Ov002_ResolveDustTornado;
extern CardFunction Ov002_ResolveSummonAndLinkTarget;
extern CardFunction Ov002_ResolveEarthshaker;
extern CardFunction Ov002_ResolveUseAttackerAttackForLifePoints;
extern CardFunction Ov002_ResolveMirrorWall;
extern CardFunction Ov002_ResolveDestroyAndDamageBoth;
extern CardFunction Ov002_ResolveSebeksBlessing;
extern CardFunction Ov002_ResolveRiryoku;
extern CardFunction Ov002_ResolveReturnSelfToDeckAndShuffle;
extern CardFunction Ov002_ResolveSoulExchange;
extern CardFunction Ov002_ResolveChosenOne;
extern CardFunction Ov002_ResolveMaskOfWeakness;
extern CardFunction Ov002_ResolveMaskOfDispel;
extern CardFunction Ov002_ResolveDeFusion;
extern CardFunction Ov002_ResolveBurningLand;
extern CardFunction Ov002_ResolveColdWave;
extern CardFunction Ov002_ResolveApplyCalculatedMonsterEffects;
extern CardFunction Ov002_ResolveShift;
extern CardFunction Ov002_ResolveMagicDrain;
extern CardFunction Ov002_ResolveShadowOfEyes;
extern CardFunction Ov002_ResolveMonsterRecovery;
extern CardFunction Ov002_ResolveCreatureSwap;
extern CardFunction Ov002_ResolveMysticBox;
extern CardFunction Ov002_ResolveEquipAndSumBorrowedAttack;
extern CardFunction Ov002_ResolveDestroyThenSummonFromList;
extern CardFunction Ov002_ResolveReviveAndWeakenByGraveTypes;
extern CardFunction Ov002_ResolveOfferingsToTheDoomed;
extern CardFunction Ov002_ResolveExchange;
extern CardFunction Ov002_ResolveDarkSpiritOfTheSilent;
extern CardFunction Ov002_ResolveJudgmentOfAnubis;
extern CardFunction Ov002_ResolveFoolishBurial;
extern CardFunction Ov002_ResolveMakiu;
extern CardFunction Ov002_ResolveCollectedPower;
extern CardFunction Ov002_ResolveRoyalCommand;
extern CardFunction Ov002_ResolveApplyKindFourPlayerEffect;
extern CardFunction Ov002_ResolveBaitDoll;
extern CardFunction Ov002_ResolveReturnRemovedTargetsToGrave;
extern CardFunction Ov002_ResolveAmazonessArchers;
extern CardFunction Ov002_ResolveRopeOfLife;
extern CardFunction Ov002_ResolveAmazonessSpellcaster;
extern CardFunction Ov002_ResolveDramaticRescue;
extern CardFunction Ov002_ResolveThePuppetMagicOfDarkRuler;
extern CardFunction Ov002_ResolveApplyTurnPlayerEffect;
extern CardFunction Ov002_ResolveAWingbeatOfGiantDragon;
extern CardFunction Ov002_ResolveDragonsGunfire;
extern CardFunction Ov002_ResolveStampingDestruction;
extern CardFunction Ov002_ResolveDraggedDownIntoTheGrave;
extern CardFunction Ov002_ResolveDeSpellGermWeapon;
extern CardFunction Ov002_ResolveExchangeOfTheSpirit;
extern CardFunction Ov002_ResolveBlastHeldByATribute;
extern CardFunction Ov002_ResolveSilentFiend;
extern CardFunction Ov002_ResolveFengshengMirror;
extern CardFunction Ov002_ResolveMagicReflector;
extern CardFunction Ov002_ResolveBlastWithChain;
extern CardFunction Ov002_ResolveBubbleCrash;
extern CardFunction Ov002_ResolveBottomlessTrapHole;
extern CardFunction Ov002_ResolveDropOff;
extern CardFunction Ov002_ResolveFiendComedian;
extern CardFunction Ov002_ResolveLastTurn;
extern CardFunction Ov002_ResolveBookOfLife;
extern CardFunction Ov002_ResolveBookOfTaiyou;
extern CardFunction Ov002_ResolveTimidity;
extern CardFunction Ov002_ResolveTrapDustshoot;
extern CardFunction Ov002_ResolveRecklessGreed;
extern CardFunction Ov002_ResolveDarkDesignator;
extern CardFunction Ov002_ResolveMonsterRelief;
extern CardFunction Ov002_ResolveSummonMatchingDeckCopies;
extern CardFunction Ov002_ResolveEnemyController;
extern CardFunction Ov002_ResolveReasoning;
extern CardFunction Ov002_ResolveDifferentDimensionCapsule;
extern CardFunction Ov002_ResolveHieroglyphLithograph;
extern CardFunction Ov002_ResolveRoyalTribute;
extern CardFunction Ov002_ResolveReversalQuiz;
extern CardFunction Ov002_ResolveShuffleHandAndRedraw;
extern CardFunction Ov002_ResolveSummonTargetStatCopy;
extern CardFunction Ov002_ResolveCombinationAttack;
extern CardFunction Ov002_ResolveAnte;
extern CardFunction Ov002_ResolveDestroyAndSendHandToGrave;
extern CardFunction Ov002_ResolvePineappleBlast;
extern CardFunction Ov002_ResolveSummonUsingTargetStats;
extern CardFunction Ov002_ResolveFormationUnion;
extern CardFunction Ov002_ResolveDiffusionWaveMotion;
extern CardFunction Ov002_ResolveEmblemOfDragonDestroyer;
extern CardFunction Ov002_ResolveExhaustingSpell;
extern CardFunction Ov002_ResolvePlaceTrapAsMonster;
extern CardFunction Ov002_ResolveFairyOfTheSpring;
extern CardFunction Ov002_ResolveStaunchDefender;
extern CardFunction Ov002_ResolveOjamaTrio;
extern CardFunction Ov002_ResolveSkillDrain;
extern CardFunction Ov002_ResolveSoulTaker;
extern CardFunction Ov002_ResolveMagicalDimension;
extern CardFunction Ov002_ResolveYuJoFriendship;
extern CardFunction Ov002_ResolveUnity;
extern CardFunction Ov002_ResolveFinalCountdown;
extern CardFunction Ov002_ResolveSummonDistinctDarkScorpions;
extern CardFunction Ov002_ResolveFrozenSoul;
extern CardFunction Ov002_ResolveSpellVanishing;
extern CardFunction Ov002_ResolveCalculateTargetStatEffect;
extern CardFunction Ov002_ResolveDDDesignator;
extern CardFunction Ov002_ResolveBigBurn;
extern CardFunction Ov002_ResolveCursedSealOfTheForbiddenSpell;
extern CardFunction Ov002_ResolveSpatialCollapse;
extern CardFunction Ov002_ResolveChainDisappearance;
extern CardFunction Ov002_ResolveDarkMirrorForce;
extern CardFunction Ov002_ResolveDimensionFusion;
extern CardFunction Ov002_ResolveJadeInsectWhistle;
extern CardFunction Ov002_ResolveAHeroEmerges;
extern CardFunction Ov002_ResolveSelfDestructButton;
extern CardFunction Ov002_ResolveSixthSense;
extern CardFunction Ov002_ResolveBurstStreamOfDestruction;
extern CardFunction Ov002_ResolveMonsterGate;
extern CardFunction Ov002_ResolveEarthquake;
extern CardFunction Ov002_ResolveLightOfJudgment;
extern CardFunction Ov002_ResolveNinjitsuArtOfTransformation;
extern CardFunction Ov002_ResolveBeckoningLight;
extern CardFunction Ov002_ResolveCard7;
extern CardFunction Ov002_ResolveEnchantingFittingRoom;
extern CardFunction Ov002_ResolveTheLawOfTheNormal;
extern CardFunction Ov002_ResolveApplyToFittingSlotsAndPlayer;
extern CardFunction Ov002_ResolveDoraOfFate;
extern CardFunction Ov002_ResolveCurseOfAnubis;
extern CardFunction Ov002_ResolveDesertSunlight;
extern CardFunction Ov002_ResolveTributeTargetThenDestroy;
extern CardFunction Ov002_ResolveInfernoTempest;
extern CardFunction Ov002_ResolveAbyssalDesignator;
extern CardFunction Ov002_ResolveInfernoFireBlast;
extern CardFunction Ov002_ResolveBigWaveSmallWave;
extern CardFunction Ov002_ResolveApplyTurnTargetEffect;
extern CardFunction Ov002_ResolveHeavySlump;
extern CardFunction Ov002_ResolveSealedGoldCoffer;
extern CardFunction Ov002_ResolveMagiciansCircle;
extern CardFunction Ov002_ResolveMagiciansUnite;
extern CardFunction Ov002_ResolveSerialSpell;
extern CardFunction Ov002_ResolveTriangleEcstasySpark;
extern CardFunction Ov002_ResolveBackToSquareOne;
extern CardFunction Ov002_ResolveXingZhenHu;
extern CardFunction Ov002_ResolveFuhRinKaZan;
extern CardFunction Ov002_ResolveCoveringFire;
extern CardFunction Ov002_ResolveOwnersSeal;
extern CardFunction Ov002_ResolveSwordsOfConcealingLight;
extern CardFunction Ov002_ResolvePenaltyGame;
extern CardFunction Ov002_ResolveBeastSoulSwap;
extern CardFunction Ov002_ResolveAssaultOnGHQ;
extern CardFunction Ov002_ResolvePikerusSecondSight;
extern CardFunction Ov002_ResolveDeal1000PerSlotThenDestroy;
extern CardFunction Ov002_ResolveLevelConversionLab;
extern CardFunction Ov002_ResolveBubbleShuffle;
extern CardFunction Ov002_ResolveSystemDown;
extern CardFunction Ov002_ResolvePotOfGenerosity;
extern CardFunction Ov002_ResolveFireDarts;
extern CardFunction Ov002_ResolveSpiritualWaterArtAoi;
extern CardFunction Ov002_ResolveSpiritualWindArtMiyabi;
extern CardFunction Ov002_ResolveARivalAppears;
extern CardFunction Ov002_ResolveDDTrapHole;
extern CardFunction Ov002_ResolveConscription;
extern CardFunction Ov002_ResolveCopyGraveEffectAndRemove;
extern CardFunction Ov002_ResolveLevelModulation;
extern CardFunction Ov002_ResolveOjamuscle;
extern CardFunction Ov002_ResolveFeatherShot;
extern CardFunction Ov002_ResolveChthonianPolymer;
extern CardFunction Ov002_ResolveChthonianBlast;
extern CardFunction Ov002_ResolveHeroBarrier;
extern CardFunction Ov002_ResolvePotOfAvarice;
extern CardFunction Ov002_ResolveDarkWorldLightning;
extern CardFunction Ov002_ResolveReviveUnlessPlayerHasSummonMark;
extern CardFunction Ov002_ResolveChangeAnsweredEffect;
extern CardFunction Ov002_ResolveSimultaneousLoss;
extern CardFunction Ov002_ResolveRollOut;
extern CardFunction Ov002_ResolveClayCharge;
extern CardFunction Ov002_ResolveMagicalMallet;
extern CardFunction Ov002_ResolveInfernoRecklessSummon;
extern CardFunction Ov002_ResolveAncientGearFactory;
extern CardFunction Ov002_ResolveKarmaCut;
extern CardFunction Ov002_ResolveNextToBeLost;
extern CardFunction Ov002_ResolveGenerationShift;
extern CardFunction Ov002_ResolveFullSalvo;
extern CardFunction Ov002_ResolveSuccessProbability0;
extern CardFunction Ov002_ResolveGoblinOutOfTheFryingPan;
extern CardFunction Ov002_ResolveMalfunction;
extern CardFunction Ov002_ResolveSummonOrAddDeckChoice;
extern CardFunction Ov002_ResolveMisfortune;
extern CardFunction Ov002_ResolveGrandConvergence;
extern CardFunction Ov002_ResolveHEROFlash;
extern CardFunction Ov002_ResolveDestructionOfDestiny;
extern CardFunction Ov002_ResolveDShield;
extern CardFunction Ov002_ResolveElementalAbsorber;
extern CardFunction Ov002_ResolveMacroCosmos;
extern CardFunction Ov002_ResolveMarkTargetDestroyOrSummon;
extern CardFunction Ov002_ResolveLifeEqualizer;
extern CardFunction Ov002_ResolveForcedBack;
extern CardFunction Ov002_ResolveHystericParty;
extern CardFunction Ov002_ResolveDestinyMirage;
extern CardFunction Ov002_ResolveContact;
extern CardFunction Ov002_ResolveCommonSoul;
extern CardFunction Ov002_ResolveSummonFromDeckOrTake2000;
extern CardFunction Ov002_ResolveThePathsOfDestiny;
extern CardFunction Ov002_ResolveRoyalWritOfTaxation;
extern CardFunction Ov002_ResolveTailSwipe;
extern CardFunction Ov002_ResolveAncientGearExplosive;
extern CardFunction Ov002_ResolveCounterCleaner;
extern CardFunction Ov002_ResolveLevelDown;
extern CardFunction Ov002_ResolveChangeLifeAndRecycleByChain;
extern CardFunction Ov002_ResolveVanitysCall;
extern CardFunction Ov002_ResolveEdgeHammer;
extern CardFunction Ov002_ResolveCancelAttackThenSearchDeck;
extern CardFunction Ov002_ResolveMercilessCrossout;
extern CardFunction Ov002_ResolveDamagePolylizer;
extern CardFunction Ov002_ResolveFusionGuard;
extern CardFunction Ov002_ResolveOverDestiny;
extern CardFunction Ov002_ResolveEternalDread;
extern CardFunction Ov002_ResolveBothDrawThenDiscard;
extern CardFunction Ov002_ResolveFusionFromList;
extern CardFunction Ov002_ResolveInstantFusion;
extern CardFunction Ov002_ChooseMooyanCurry;
extern CardFunction Ov002_ChooseOwnPlayer;
extern CardFunction Ov002_ChooseKunaiWithChain;
extern CardFunction Ov002_Choose7Completed;
extern CardFunction Ov002_ChooseFieldTargetAndSaveId;
extern CardFunction Ov002_ChooseSummonEventSlot;
extern CardFunction Ov002_ChooseTwoProngedAttack;
extern CardFunction Ov002_ChooseTailorOfTheFickle;
extern CardFunction Ov002_ChooseRiryoku;
extern CardFunction Ov002_ChooseShift;
extern CardFunction Ov002_ChooseOneTargetEachSide;
extern CardFunction Ov002_ChooseGroundCollapse;
extern CardFunction Ov002_ChooseFieldTargetAfterThreeEffects;
extern CardFunction Ov002_ChooseScrollOfBewitchment;
extern CardFunction Ov002_ChooseDarkSpiritOfTheSilent;
extern CardFunction Ov002_ChooseBarkOfDarkRuler;
extern CardFunction Ov002_ChooseMarkFittingSummonSlots;
extern CardFunction Ov002_ChooseBookOfLife;
extern CardFunction Ov002_ChoosePyramidEnergy;
extern CardFunction Ov002_ChooseStoreEventSlotCopy;
extern CardFunction Ov002_ChooseFormationUnion;
extern CardFunction Ov002_ChooseSwordOfTheSoulEater;
extern CardFunction Ov002_ChooseAbyssalDesignator;
extern CardFunction Ov002_ChooseCopiedSpellTargets;
extern CardFunction Ov002_ChooseBubbleShuffle;
extern CardFunction Ov002_ChooseDDTrapHole;
extern CardFunction Ov002_ChooseListCopyThenEffectTargets;
extern CardFunction Ov002_RevealFaceDownDefender;
extern CardFunction Ov002_ChooseInfernoRecklessSummon;
extern CardFunction Ov002_ChooseSeismicShockwave;
extern CardFunction Ov002_CanActivateRitualSummon;
extern CardFunction Ov002_ResolveRitualSummon;
extern CardFunction Ov002_CanActivateNever;

const CardEffect gOv002_Category0Effects[812] = {
    { COCOON_OF_EVOLUTION, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateCocoonOfEvolution, Ov002_StartCocoonOfEvolution, Ov002_ChooseEquipTarget },
    { LEGENDARY_SWORD, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SWORD_OF_DARK_DESTRUCTION, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { DARK_ENERGY, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { AXE_OF_DESPAIR, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { LASER_CANNON_ARMOR, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { INSECT_ARMOR_WITH_LASER_CANNON, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { ELFS_LIGHT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { BEAST_FANGS, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { STEEL_SHELL, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { VILE_GERMS, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { BLACK_PENDANT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SILVER_BOW_AND_ARROW, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { HORN_OF_LIGHT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { HORN_OF_THE_UNICORN, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { DRAGON_TREASURE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { ELECTRO_WHIP, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { CYBER_SHIELD, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { ELEGANT_EGOTIST, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateElegantEgotist, 0,
      0 },
    { MYSTICAL_MOON, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { STOP_DEFENSE, Ov002_ResolveStopDefense, Ov002_FitsSlotStopDefense, 0, 0,
      Ov002_ChooseFieldTarget },
    { MALEVOLENT_NUZZLER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { VIOLET_CRYSTAL, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { BOOK_OF_SECRET_ARTS, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { INVIGORATION, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MACHINE_CONVERSION_FACTORY, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { RAISE_BODY_HEAT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { FOLLOW_WIND, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { POWER_OF_KAISHIN, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { DRAGON_CAPTURE_JAR, Ov002_ResolveDragonCaptureJar, 0, 0, 0, 0 },
    { FOREST, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { WASTELAND, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { MOUNTAIN, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { SOGEN, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { UMI, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { YAMI, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { DARK_HOLE, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyAllMonsters, 0, 0, 0 },
    { RAIGEKI, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingMonsters, 0, 0, 0 },
    { MOOYAN_CURRY, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseMooyanCurry },
    { RED_MEDICINE, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOwnPlayer },
    { GOBLIN_S_SECRET_REMEDY, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOwnPlayer },
    { SOUL_OF_THE_PURE, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOwnPlayer },
    { DIAN_KETO_THE_CURE_MASTER, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOwnPlayer },
    { SPARKS, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOpponent },
    { HINOTAMA, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOpponent },
    { FINAL_FLAME, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOpponent },
    { OOKAZI, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOpponent },
    { TREMENDOUS_FIRE, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { SWORDS_OF_REVEALING_LIGHT, Ov002_ResolveFlipFittingSlots,
      Ov002_FitsSlotRevealOpposingMonster, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { SPELLBINDING_CIRCLE, Ov002_ResolveLinkTargetToSource,
      Ov002_FitsSlotTargetableOpposingMonster, 0, 0, Ov002_ChooseFieldTarget },
    { DARK_PIERCING_LIGHT, Ov002_ResolveFlipFittingSlots, Ov002_FitsSlotRevealOpposingMonster, 0,
      0, 0 },
    { KUNAI_WITH_CHAIN, Ov002_ResolveKunaiWithChain, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateKunaiWithChain, 0, Ov002_ChooseKunaiWithChain },
    { MAGICAL_LABYRINTH, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { WARRIOR_ELIMINATION, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { SALAMANDRA, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { ETERNAL_REST, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { MEGAMORPH, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { METALMORPH, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { ACID_RAIN, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction,
      0, 0, 0 },
    { CRUSH_CARD_VIRUS, Ov002_ResolveVirusDestruction, Ov002_FitsSlotTributeByStats, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { ERADICATING_AEROSOL, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { BREATH_OF_LIGHT, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { ETERNAL_DRAUGHT, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { BRIGHT_CASTLE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SHADOW_SPELL, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotTargetableOpposingFaceUp, 0, 0,
      Ov002_ChooseFieldTarget },
    { BLACK_LUSTER_RITUAL, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { ZERA_RITUAL, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { HARPIES_FEATHER_DUSTER, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotDestroyOpposingSpellTraps, 0, 0, 0 },
    { 0x1247, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x1248, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x124a, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x124b, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x124d, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { HOUSE_OF_ADHESIVE_TAPE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSummonTrapStatThreshold,
      Ov002_CanActivateNormalOrFlipSummonResponse, 0, Ov002_ChooseSummonEventSlot },
    { EATGABOON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSummonTrapStatThreshold,
      Ov002_CanActivateNormalOrFlipSummonResponse, 0, Ov002_ChooseSummonEventSlot },
    { ACID_TRAP_HOLE, Ov002_ResolveAcidTrapHole, Ov002_FitsSlotAcidTrapHole, 0, 0,
      Ov002_ChooseFieldTarget },
    { WIDESPREAD_RUIN, Ov002_ResolveDestroyByExtremeStat, Ov002_FitsSlotWidespreadRuin,
      Ov002_CanActivateOnOpposingAttack, 0, 0 },
    { REVERSE_TRAP, Ov002_ResolveReverseTrap, 0, 0, 0, 0 },
    { 0x1258, Ov002_ResolveTrapProtection, 0, Ov002_CanActivateOnThreatToOtherTrap, 0, 0 },
    { 0x125a, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x125c, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x125e, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x125f, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x1261, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { FORTRESS_WHALES_OATH, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { DARK_MAGIC_RITUAL, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { TIME_MACHINE, Ov002_ResolveTimeMachine, 0, Ov002_CanActivateTimeMachine, 0, 0 },
    { TOON_WORLD, 0, 0, 0, Ov002_StartPayLifePoints, 0 },
    { GORGON_S_EYE, Ov002_ResolveApplyPlayerZeroEffect, 0, 0, 0, 0 },
    { BLACK_ILLUSION_RITUAL, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { BRAIN_CONTROL, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlFaceUpByRule,
      Ov002_CanActivateWithFreeMonsterZone, Ov002_StartPayLifePoints, Ov002_ChooseFieldTarget },
    { NEGATE_ATTACK, Ov002_ResolveNegateAttack, 0, Ov002_CanActivateTargetAttacker, 0,
      Ov002_ChooseAttackingSlot },
    { MULTIPLY, Ov002_ResolveMultiply, Ov002_FitsSlotFaceUpTributeForSummon,
      Ov002_CanActivateMultiply, Ov002_StartSelectAndTributeMonster, 0 },
    { CARD_7_COMPLETED, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_Choose7Completed },
    { LIGHTFORCE_SWORD, Ov002_ResolveLightforceSword, 0, Ov002_CanActivateWithCardsInOpposingHand,
      0, 0 },
    { THE_FLUTE_OF_SUMMONING_DRAGON, Ov002_ResolveTheFluteOfSummoningDragon, 0,
      Ov002_CanActivateTheFluteOfSummoningDragon, 0, 0 },
    { SHIELD_SWORD, Ov002_ResolveApplyKindTwoToFittingSlots, Ov002_FitsSlotFaceUpGroupEffect, 0, 0,
      0 },
    { GRACEFUL_CHARITY, Ov002_ResolveDrawThenDiscard, 0, Ov002_CanActivateWithEnoughCardsToDraw, 0,
      Ov002_ChooseOwnPlayer },
    { CHAIN_DESTRUCTION, Ov002_ResolveChainDestruction, Ov002_FitsSlotLowAtkSummonOrMachine, 0, 0,
      Ov002_ChooseFieldTargetAndSaveId },
    { MESMERIC_CONTROL, Ov002_ResolveMesmericControl, 0, 0, 0, Ov002_ChooseOpponent },
    { GRACEFUL_DICE, Ov002_ResolveRollForMonsterStatChange, Ov002_FitsSlotOwnFaceUpGroupEffect, 0,
      0, 0 },
    { SKULL_DICE, Ov002_ResolveRollForMonsterStatChange, Ov002_FitsSlotOpposingFaceUpGroupEffect,
      0, 0, 0 },
    { MIND_CONTROL, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateWithFreeMonsterZone, 0, Ov002_ChooseFieldTarget },
    { SCAPEGOAT, Ov002_ResolveSummonSheepOrLambTokens, 0, Ov002_CanActivateSummonSheepOrLambTokens,
      Ov002_StartAddPlayerEffectForCopy, 0 },
    { AMPLIFIER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { CARD_DESTRUCTION, Ov002_ResolveCardDestruction, 0, Ov002_CanActivateCardDestruction, 0, 0 },
    { TRAGEDY, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingDefenceMonster,
      Ov002_CanActivateTragedy, 0, 0 },
    { 0x12da, Ov002_ResolveToggleFirstChoice, 0, Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { DARK_MAGIC_CURTAIN, Ov002_ResolveDarkMagicCurtain, 0, Ov002_CanActivateDarkMagicCurtain,
      Ov002_StartDarkMagicCurtain, 0 },
    { MAGICAL_ARM_SHIELD, Ov002_ResolveMagicalArmShield, Ov002_FitsSlotMagicalArmShield,
      Ov002_CanActivateMagicalArmShield, 0, Ov002_ChooseFieldTarget },
    { FISSURE, Ov002_ResolveDestroyByExtremeStat, Ov002_FitsSlotFissure, 0, 0, 0 },
    { TRAP_HOLE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSummonTrapStatThreshold,
      Ov002_CanActivateNormalOrFlipSummonResponse, 0, Ov002_ChooseSummonEventSlot },
    { POLYMERIZATION, Ov002_ResolveFusionSummon, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { REMOVE_TRAP, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTrap, 0, 0,
      Ov002_ChooseFieldTarget },
    { TWO_PRONGED_ATTACK, Ov002_ResolveTwoProngedAttack, Ov002_FitsSlotTwoProngedAttack,
      Ov002_CanActivateTwoProngedAttack, 0, Ov002_ChooseTwoProngedAttack },
    { BLUE_MEDICINE, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOwnPlayer },
    { RAIMEI, Ov002_ResolveLifePointChanges, 0, 0, 0, Ov002_ChooseOpponent },
    { MONSTER_REBORN, Ov002_ResolveMonsterReborn, 0, Ov002_CanActivateMonsterReborn, 0,
      Ov002_ChooseListTarget },
    { DE_SPELL, Ov002_ResolveRevealAndTestForDestruction, Ov002_FitsSlotSpellOrSetDestruction, 0,
      0, Ov002_ChooseFieldTarget },
    { POT_OF_GREED, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithEnoughCardsToDraw, 0,
      Ov002_ChooseOwnPlayer },
    { GRAVEDIGGER_GHOUL, Ov002_ResolveRemoveGraveTargets, 0,
      Ov002_CanActivateRemoveFromOpposingGrave, 0, Ov002_ChooseGraveRemovalTargets },
    { BURNING_SPEAR, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { GUST_FAN, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { THE_INEXPERIENCED_SPY, Ov002_ResolveTheInexperiencedSpy, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseOpponent },
    { REINFORCEMENTS, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { CASTLE_WALLS, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { ULTIMATE_OFFERING, Ov002_ResolveUltimateOffering, 0, Ov002_CanActivateUltimateOffering,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { ANCIENT_TELESCOPE, Ov002_ResolveAncientTelescope, 0,
      Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { 0x12f5, Ov002_ResolveBlockEffectAndApplyFollowUp, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { 0x12f6, Ov002_ResolveBlockEffectAndApplyFollowUp, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { 0x12f7, Ov002_ResolveBlockEffectAndApplyFollowUp, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { TRIBUTE_TO_THE_DOOMED, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { SOUL_RELEASE, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateSoulRelease, 0,
      Ov002_ChooseGraveRemovalTargets },
    { THE_CHEERFUL_COFFIN, Ov002_ResolveTheCheerfulCoffin, 0,
      Ov002_CanActivateWithAnyMonsterInHand, 0, Ov002_ChooseOwnPlayer },
    { 0x12fb, Ov002_ResolveSendMarkedMonstersToGrave, 0, 0, 0, 0 },
    { CHANGE_OF_HEART, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotTakeControlTarget,
      Ov002_CanActivateWithFreeMonsterZone, 0, Ov002_ChooseFieldTarget },
    { SOLEMN_JUDGMENT, Ov002_ResolveSolemnJudgment, 0, Ov002_CanActivateSolemnJudgment,
      Ov002_StartPayLifePoints, 0 },
    { MAGIC_JAMMER, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartDiscardCost, 0 },
    { SEVEN_TOOLS_OF_THE_BANDIT, Ov002_ResolveNegateAndDestroyEffect, 0,
      Ov002_CanActivateSpellTrapResponse, Ov002_StartPayLifePoints, 0 },
    { HORN_OF_HEAVEN, Ov002_ResolveNegateAndDestroySummon, 0, Ov002_CanActivateHornOfHeaven,
      Ov002_StartHornOfHeaven, 0 },
    { JUST_DESSERTS, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateLifePointChange, 0, 0 },
    { ROYAL_DECREE, Ov002_ResolveContinuousNoOp, 0, 0, 0, 0 },
    { 0x1303, Ov002_ResolveFusionSummon, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { LAST_DAY_OF_WITCH, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { EXILE_OF_THE_WICKED, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { RESTRUCTER_REVOLUTION, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseOpponent },
    { FUSION_SAGE, Ov002_ResolveSearchPolymerization, 0, Ov002_CanActivateWithCardsInOwnDeck, 0,
      0 },
    { SWORD_OF_DEEP_SEATED, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { BLOCK_ATTACK, Ov002_ResolveBlockAttack, Ov002_FitsSlotBlockAttack, 0, 0,
      Ov002_ChooseFieldTarget },
    { THE_UNHAPPY_MAIDEN, Ov002_ResolveTheUnhappyMaiden, 0, 0, 0, 0 },
    { GERM_INFECTION, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { PARALYZING_POTION, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { LAST_WILL, Ov002_ResolveLastWill, 0, 0, 0, 0 },
    { WABOKU, Ov002_ResolveWaboku, 0, 0, 0, 0 },
    { MIRROR_FORCE, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingAttackPosition,
      Ov002_CanActivateOnOpposingAttack, 0, 0 },
    { RING_OF_MAGNETISM, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SHARE_THE_PAIN, Ov002_ResolveShareThePain, 0, Ov002_CanActivateShareThePain,
      Ov002_StartChooseOneTribute, 0 },
    { STIM_PACK, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { HEAVY_STORM, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyAllOtherSpellTraps, 0, 0,
      0 },
    { 0x131c, Ov002_ResolveBlockEffectAndApplyFollowUp, Ov002_FitsSlotDestroyOpposingSpellTraps,
      Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { CURSE_OF_FIEND, Ov002_ResolveCurseOfFiend, 0, Ov002_CanActivateCurseOfFiend, 0, 0 },
    { UPSTART_GOBLIN, Ov002_ResolveUpstartGoblin, 0, Ov002_CanActivateWithEnoughCardsToDraw, 0, 0 },
    { FINAL_DESTINY, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherAffectedCard,
      Ov002_CanActivateFinalDestiny, Ov002_StartDiscardCost, 0 },
    { SNATCH_STEAL, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithFreeMonsterZone, 0, Ov002_ChooseEquipTarget },
    { CHORUS_OF_SANCTUARY, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { CONFISCATION, Ov002_ResolveDiscardFromChosenHand, 0,
      Ov002_CanActivateWithCardsInOpposingHand, Ov002_StartPayLifePoints, Ov002_ChooseOpponent },
    { DELINQUENT_DUO, Ov002_ResolveDelinquentDuo, 0, Ov002_CanActivateWithCardsInOpposingHand,
      Ov002_StartPayLifePoints, Ov002_ChooseOpponent },
    { DARKNESS_APPROACHES, Ov002_ResolveDarknessApproaches, Ov002_FitsSlotTurnMonsterFaceDown,
      Ov002_CanActivateDarknessApproaches, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { FAIRYS_HAND_MIRROR, Ov002_ResolveRedirectEffectTarget, 0, Ov002_CanActivateFairysHandMirror,
      0, Ov002_ChooseReplacementEffectTarget },
    { TAILOR_OF_THE_FICKLE, Ov002_ResolveTailorOfTheFickle, Ov002_FitsSlotTailorOfTheFickle, 0, 0,
      Ov002_ChooseTailorOfTheFickle },
    { RUSH_RECKLESSLY, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { THE_RELIABLE_GUARDIAN, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget,
      0, 0, Ov002_ChooseFieldTarget },
    { THE_FORCEFUL_SENTRY, Ov002_ResolveTheForcefulSentry, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseOpponent },
    { MYSTICAL_SPACE_TYPHOON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap, 0,
      0, Ov002_ChooseFieldTarget },
    { GIANT_TRUNADE, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotOtherSpellTrap, 0, 0, 0 },
    { PAINFUL_CHOICE, Ov002_ResolvePainfulChoice, 0, Ov002_CanActivateWithFiveListableCards, 0, 0 },
    { SNAKE_FANG, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { GAIA_POWER, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { UMIIRUKA, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { MOLTEN_DESTRUCTION, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { RISING_AIR_CURRENT, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { LUMINOUS_SPARK, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { MYSTIC_PLASMA_ZONE, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { MICHIZURE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyMonsterTarget,
      Ov002_CanActivateMichizure, 0, Ov002_ChooseFieldTarget },
    { GUST, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateOnOwnCardMovedByOpponent, 0, Ov002_ChooseFieldTarget },
    { DRIVING_SNOW, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateOnOwnCardMovedByOpponent, 0, Ov002_ChooseFieldTarget },
    { ARMORED_GLASS, Ov002_ResolveApplyPlayerZeroEffect, 0, Ov002_CanActivateArmoredGlass, 0, 0 },
    { WORLD_SUPPRESSION, Ov002_ResolveApplyPlayerZeroEffect, 0,
      Ov002_CanActivateRespondBySpellTrapIcon, 0, 0 },
    { MYSTIC_PROBE, Ov002_ResolveApplyPlayerZeroEffect, 0, Ov002_CanActivateRespondBySpellTrapIcon,
      0, 0 },
    { METAL_DETECTOR, Ov002_ResolveApplyPlayerZeroEffect, 0,
      Ov002_CanActivateRespondBySpellTrapIcon, 0, 0 },
    { NUMINOUS_HEALER, Ov002_ResolveRepeatLifeChangePerGraveCopy, 0,
      Ov002_CanActivateOnTakingDamage, 0, 0 },
    { APPROPRIATE, 0, 0, Ov002_CanActivateAppropriate, 0, 0 },
    { FORCED_REQUISITION, 0, 0, Ov002_CanActivateForcedRequisition, 0, 0 },
    { MINOR_GOBLIN_OFFICIAL, 0, 0, Ov002_CanActivateMinorGoblinOfficial, 0, 0 },
    { GAMBLE, Ov002_ResolveGamble, 0, Ov002_CanActivateGamble, 0, 0 },
    { DNA_SURGERY, 0, 0, 0, 0, Ov002_ChooseMonsterType },
    { THE_REGULATION_OF_TRIBE, 0, 0, 0, 0, Ov002_ChooseMonsterType },
    { BACKUP_SOLDIER, Ov002_ResolveRecoverGraveTargets, 0,
      Ov002_CanActivateWithFiveMonstersInGrave, 0, Ov002_ChooseMultipleListTargets },
    { ATTACK_AND_RECEIVE, Ov002_ResolveRepeatLifeChangePerGraveCopy, 0,
      Ov002_CanActivateOnTakingDamage, 0, 0 },
    { MAJOR_RIOT, Ov002_ResolveMajorRiot, 0, Ov002_CanActivateOnOwnCardMovedByOpponent, 0, 0 },
    { CEASEFIRE, Ov002_ResolveFlipAndCountEffectMonsters, 0,
      Ov002_CanActivateRevealOrCountEffectMonsters, 0, 0 },
    { IMPERIAL_ORDER, Ov002_ResolveContinuousNoOp, 0, 0, 0, 0 },
    { MAGICAL_HATS, Ov002_ResolveMagicalHats, Ov002_FitsSlotMagicalHats,
      Ov002_CanActivateSetTwoCardsDuringEnemyBattle, 0, Ov002_ChooseFieldTarget },
    { NOBLEMAN_OF_CROSSOUT, Ov002_ResolveRemoveTargetAndDeckCopies, Ov002_FitsSlotFaceDownMonster,
      0, 0, Ov002_ChooseFieldTarget },
    { NOBLEMAN_OF_EXTERMINATION, Ov002_ResolveRemoveTargetAndDeckCopies,
      Ov002_FitsSlotNoblemanOfExtermination, 0, 0, Ov002_ChooseFieldTarget },
    { THE_SHALLOW_GRAVE, Ov002_ResolveReviveForBothPlayers, 0,
      Ov002_CanActivateSummonFromBothGraves, 0, Ov002_ChooseGraveTargetsForBothPlayers },
    { PREMATURE_BURIAL, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { PROHIBITION, Ov002_ResolveProhibition, 0, 0, 0, Ov002_ChooseDeclaredCardName },
    { TIME_SEAL, Ov002_ResolveSkipOpponentDraw, 0, 0, 0, 0 },
    { GRAVEROBBER, Ov002_ResolveGraverobber, 0, Ov002_CanActivateGraverobber, 0,
      Ov002_ChooseListTarget },
    { GIFT_OF_THE_MYSTICAL_ELF, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateLifePointChange,
      0, 0 },
    { THE_EYE_OF_TRUTH, Ov002_ResolveTheEyeOfTruth, 0, 0, 0, 0 },
    { DUST_TORNADO, Ov002_ResolveDustTornado, Ov002_FitsSlotDestroyOpposingSpellTrapTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { CALL_OF_THE_HAUNTED, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, 0, Ov002_ChooseListTarget },
    { SOLOMON_S_LAWBOOK, Ov002_ResolveApplyOwnPlayerEffectByTurn, 0, 0, 0, 0 },
    { EARTHSHAKER, Ov002_ResolveEarthshaker, 0, Ov002_CanActivateEarthshaker, 0, 0 },
    { ENCHANTED_JAVELIN, Ov002_ResolveUseAttackerAttackForLifePoints, 0,
      Ov002_CanActivateTargetAttacker, 0, Ov002_ChooseAttackingSlot },
    { MIRROR_WALL, Ov002_ResolveMirrorWall, 0, 0, 0, 0 },
    { WINDSTORM_OF_ETAQUA, Ov002_ResolveSwitchFittingPositions,
      Ov002_FitsSlotOpposingFaceUpGroupEffect, 0, 0, 0 },
    { RING_OF_DESTRUCTION, Ov002_ResolveDestroyAndDamageBoth,
      Ov002_FitsSlotDestroyFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { SEBEK_S_BLESSING, Ov002_ResolveSebeksBlessing, 0, Ov002_CanActivateSebeksBlessing, 0,
      Ov002_ChooseAttackingSlot },
    { RIRYOKU, Ov002_ResolveRiryoku, Ov002_FitsSlotTargetableFaceUpMonster,
      Ov002_CanActivateRiryoku, 0, Ov002_ChooseRiryoku },
    { SWORD_OF_DRAGONS_SOUL, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SEAL_OF_THE_ANCIENTS, Ov002_ResolveRevealHiddenCards, Ov002_FitsSlotTargetOpposingSetCard, 0,
      Ov002_StartPayLifePoints, 0 },
    { 0x13ea, Ov002_ResolveReturnSelfToDeckAndShuffle, 0, 0, 0, 0 },
    { SOUL_EXCHANGE, Ov002_ResolveSoulExchange, Ov002_FitsSlotOpposingMonsterTarget,
      Ov002_CanActivateInMainPhaseOne, 0, Ov002_ChooseFieldTarget },
    { CHOSEN_ONE, Ov002_ResolveChosenOne, 0, Ov002_CanActivateSummonOneWithTwoNonMonsters, 0, 0 },
    { MASK_OF_WEAKNESS, Ov002_ResolveMaskOfWeakness, 0, Ov002_CanActivateMaskOfWeakness, 0,
      Ov002_ChooseAttackingSlot },
    { CURSE_OF_THE_MASKED_BEAST, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0,
      0 },
    { MASK_OF_DISPEL, Ov002_ResolveMaskOfDispel, Ov002_FitsSlotMaskOfDispel, 0, 0,
      Ov002_ChooseFieldTarget },
    { MASK_OF_THE_ACCURSED, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MASK_OF_BRUTALITY, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { RETURN_OF_THE_DOOMED, Ov002_ResolveReturnOfTheDoomed, 0, Ov002_CanActivateReturnOfTheDoomed,
      Ov002_StartReturnOfTheDoomed, 0 },
    { LIGHTNING_BLADE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { TORNADO_WALL, 0, 0, Ov002_CanActivateTornadoWall, 0, 0 },
    { FAIRY_BOX, Ov002_ResolveFairyBox, 0, 0, 0, 0 },
    { TORRENTIAL_TRIBUTE, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyAllMonsters,
      Ov002_CanActivateTorrentialTribute, 0, 0 },
    { MULTIPLICATION_OF_ANTS, Ov002_ResolveSummonTokens, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateMultiplicationOfAnts, Ov002_StartSelectAndTributeMonster, 0 },
    { DE_FUSION, Ov002_ResolveDeFusion, Ov002_FitsSlotDeFusion, Ov002_CanActivateDeFusion, 0,
      Ov002_ChooseFieldTarget },
    { JAM_DEFENDER, Ov002_ResolveRedirectAttackToFittingTarget,
      Ov002_FitsSlotOwnFaceUpTargetByTypeOrId, Ov002_CanActivateRedirectAttackOnOwnMonster, 0,
      Ov002_ChooseFieldTarget },
    { MAGIC_CYLINDER, Ov002_ResolveUseAttackerAttackForLifePoints, 0,
      Ov002_CanActivateTargetAttacker, 0, Ov002_ChooseAttackingSlot },
    { BURNING_LAND, Ov002_ResolveBurningLand, 0, 0, 0, 0 },
    { COLD_WAVE, Ov002_ResolveColdWave, 0, Ov002_CanActivateColdWave, 0, 0 },
    { FAIRY_METEOR_CRUSH, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { LIMITER_REMOVAL, Ov002_ResolveApplyCalculatedMonsterEffects,
      Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0, 0 },
    { SHIFT, Ov002_ResolveShift, Ov002_FitsSlotShift, Ov002_CanActivateRedirectAttackOrEffect, 0,
      Ov002_ChooseShift },
    { INSECT_IMITATION, Ov002_ResolveSummonFilteredDeckChoice,
      Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSpecialSummonByTribute,
      Ov002_StartSelectAndTributeMonster, 0 },
    { DIMENSIONHOLE, Ov002_ResolveDimensionhole, Ov002_FitsSlotDimensionhole, 0, 0,
      Ov002_ChooseFieldTarget },
    { MAGIC_DRAIN, Ov002_ResolveMagicDrain, 0, Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { SHADOW_OF_EYES, Ov002_ResolveShadowOfEyes, Ov002_FitsSlotShadowOfEyes,
      Ov002_CanActivateShadowOfEyes, 0, Ov002_ChooseFieldTargetAndSaveId },
    { RAIN_OF_MERCY, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { MONSTER_RECOVERY, Ov002_ResolveMonsterRecovery, Ov002_FitsSlotOwnMonsterByOwnerOrLink,
      Ov002_CanActivateMonsterRecovery, 0, Ov002_ChooseFieldTarget },
    { TYPE_ZERO_MAGIC_CRUSHER, Ov002_ResolveTypeZeroMagicCrusher, 0,
      Ov002_CanActivateDiscardSpellOrPlay, Ov002_StartTypeZeroMagicCrusher, 0 },
    { CREATURE_SWAP, Ov002_ResolveCreatureSwap, Ov002_FitsSlotExchangeControl,
      Ov002_CanActivateWithTargetsOnBothSides, 0, 0 },
    { THOUSAND_KNIVES, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOpposingMonsterTarget,
      Ov002_CanActivateWithDarkMagician, 0, Ov002_ChooseFieldTarget },
    { MYSTIC_BOX, Ov002_ResolveMysticBox, Ov002_FitsSlotMysticBox,
      Ov002_CanActivateWithTargetsOnBothSides, 0, Ov002_ChooseOneTargetEachSide },
    { GROUND_COLLAPSE, Ov002_ResolveBlockSelectedZones, 0, Ov002_CanActivateGroundCollapse, 0,
      Ov002_ChooseGroundCollapse },
    { 0x1435, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { 0x1438, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x143a, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseEquipTarget },
    { 0x143b, Ov002_ResolveRedirectAttackToFittingTarget, Ov002_FitsSlotOwnFaceUpTargetByTypeOrId,
      Ov002_CanActivateRedirectAttackOnOwnMonster, 0, Ov002_ChooseFieldTarget },
    { 0x143c, Ov002_ResolveEquipAndSumBorrowedAttack, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithEnemyOwnedMonster, 0, Ov002_ChooseEquipTarget },
    { 0x143d, Ov002_ResolveDestroyThenSummonFromList, Ov002_FitsSlotDestroyOpposingMonsters, 0, 0,
      0 },
    { 0x143e, Ov002_ResolveFieldSpellAndLifeChanges, 0, 0, 0, 0 },
    { 0x143f, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotOwnFaceUpGroupEffect,
      Ov002_CanActivateWithAllFiveDarkScorpions, 0, 0 },
    { 0x1440, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotForDarkScorpionDestruction,
      Ov002_CanActivateWithTwoDarkScorpions, Ov002_StartSelectAndSendSlot, 0 },
    { 0x1442, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x1443, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { 0x1445, Ov002_ResolveSearchOrScaleAttackByCopyCount, Ov002_FitsSlotOwnFaceUpMonsterTarget,
      Ov002_CanActivateByCopyEffectCount, Ov002_StartPayLifePoints,
      Ov002_ChooseFieldTargetAfterThreeEffects },
    { 0x1446, Ov002_ResolveReviveAndWeakenByGraveTypes, 0,
      Ov002_CanActivateSummonFromListWithDiscard, Ov002_StartDiscardHandUnlessCostSkipped,
      Ov002_ChooseListTarget },
    { JAR_OF_GREED, Ov002_ResolveDrawCards, 0, Ov002_CanActivateWithEnoughCardsToDraw, 0,
      Ov002_ChooseOwnPlayer },
    { SCROLL_OF_BEWITCHMENT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseScrollOfBewitchment },
    { UNITED_WE_STAND, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MAGE_POWER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { OFFERINGS_TO_THE_DOOMED, Ov002_ResolveOfferingsToTheDoomed,
      Ov002_FitsSlotDestroyFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { METEOR_OF_DESTRUCTION, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateMeteorOfDestruction, 0, 0 },
    { LIGHTNING_VORTEX, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingFaceUpGroupEffect,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, 0 },
    { EXCHANGE, Ov002_ResolveExchange, 0, Ov002_CanActivateWithCardsInBothHands, 0, 0 },
    { DARK_MAGICIAN_S_TOME_OF_BLACK_MAGIC, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0,
      0, Ov002_ChooseEquipTarget },
    { DESTINY_BOARD, Ov002_ResolveDestinyBoard, 0, 0, 0, 0 },
    { DARK_SPIRIT_OF_THE_SILENT, Ov002_ResolveDarkSpiritOfTheSilent,
      Ov002_FitsSlotDarkSpiritOfTheSilent, Ov002_CanActivateDarkSpiritOfTheSilent, 0,
      Ov002_ChooseDarkSpiritOfTheSilent },
    { JUDGMENT_OF_ANUBIS, Ov002_ResolveJudgmentOfAnubis, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartDiscardCost, 0 },
    { EMBODIMENT_OF_APOPHIS, Ov002_ResolvePlaceTrapAsMonster, 0,
      Ov002_CanActivateEmbodimentOfApophis, 0, 0 },
    { FOOLISH_BURIAL, Ov002_ResolveFoolishBurial, 0, Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { MAKIU, Ov002_ResolveMakiu, Ov002_FitsSlotOwnFaceUpTargetByCardRule, Ov002_CanActivateMakiu,
      0, Ov002_ChooseFieldTarget },
    { SPIRITUALISM, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotSpiritualism, 0, 0,
      Ov002_ChooseFieldTarget },
    { COLLECTED_POWER, Ov002_ResolveCollectedPower, Ov002_FitsSlotTargetableFaceUpMonster,
      Ov002_CanActivateCollectedPower, 0, Ov002_ChooseFieldTarget },
    { ROYAL_COMMAND, Ov002_ResolveRoyalCommand, 0, 0, 0, 0 },
    { RIRYOKU_FIELD, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { SKULL_LAIR, Ov002_ResolveSkullLair, Ov002_FitsSlotSkullLair,
      Ov002_CanActivateRemoveMonstersByLevel, Ov002_StartSkullLair, 0 },
    { DEAL_OF_PHANTOM, Ov002_ResolveCalculateTargetStatEffect, Ov002_FitsSlotFaceUpMonsterTarget,
      Ov002_CanActivateDealOfPhantom, 0, Ov002_ChooseFieldTarget },
    { DESTRUCTION_PUNCH, Ov002_ResolveApplyKindFourPlayerEffect, 0,
      Ov002_CanActivateOnDefenceExceedingAttack, 0, 0 },
    { THE_EMPEROR_S_HOLIDAY, Ov002_ResolveContinuousNoOp, 0, 0, 0, 0 },
    { CYCLON_LASER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SPIRIT_MESSAGE_I, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { SPIRIT_MESSAGE_N, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { SPIRIT_MESSAGE_A, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { SPIRIT_MESSAGE_L, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { BAIT_DOLL, Ov002_ResolveBaitDoll, Ov002_FitsSlotBaitDoll, 0, 0, Ov002_ChooseFieldTarget },
    { FUSION_GATE, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { EKIBYO_DRAKMORD, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MIRACLE_DIG, Ov002_ResolveReturnRemovedTargetsToGrave, 0, Ov002_CanActivateMiracleDig, 0,
      Ov002_ChooseMultipleListTargets },
    { DRAGONIC_ATTACK, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { 0x14a0, Ov002_ResolveApplyPlayerEffect, 0, 0, 0, 0 },
    { AMAZONESS_ARCHERS, Ov002_ResolveAmazonessArchers, 0, Ov002_CanActivateAmazonessArchers, 0,
      0 },
    { ROPE_OF_LIFE, Ov002_ResolveRopeOfLife, 0, Ov002_CanActivateSummonFromListWithDiscard,
      Ov002_StartRopeOfLife, 0 },
    { ENCHANTED_ARROW, Ov002_ResolveDestroyAndCountForLifeChange, Ov002_FitsSlotEnchantedArrow, 0,
      0, 0 },
    { AMAZONESS_SPELLCASTER, Ov002_ResolveAmazonessSpellcaster, Ov002_FitsSlotAmazonessSpellcaster,
      Ov002_CanActivateWithTargetsOnBothSides, 0, Ov002_ChooseOneTargetEachSide },
    { NIGHTMARE_WHEEL, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotTargetableOpposingMonster, 0,
      0, Ov002_ChooseFieldTarget },
    { DRAMATIC_RESCUE, Ov002_ResolveDramaticRescue, 0, Ov002_CanActivateDramaticRescue, 0, 0 },
    { BARK_OF_DARK_RULER, Ov002_ResolveCalculateTargetStatEffect, Ov002_FitsSlotBarkOfDarkRuler,
      Ov002_CanActivateBarkOfDarkRuler, 0, Ov002_ChooseBarkOfDarkRuler },
    { THE_PUPPET_MAGIC_OF_DARK_RULER, Ov002_ResolveThePuppetMagicOfDarkRuler,
      Ov002_FitsSlotOwnLevelSumOrGroupExclusion, Ov002_CanActivateThePuppetMagicOfDarkRuler, 0,
      Ov002_ChooseListTarget },
    { SOUL_DEMOLITION, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateSoulDemolition,
      Ov002_StartOfferEffectAndApplyCost, Ov002_ChooseSoulDemolition },
    { DOUBLE_SNARE, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDoubleSnare, 0, 0,
      Ov002_ChooseFieldTarget },
    { REINFORCEMENT_OF_THE_ARMY, Ov002_ResolveAddDeckChoiceToHand, 0,
      Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { ARRAY_OF_REVEALING_LIGHT, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, Ov002_ChooseMonsterType },
    { THE_WARRIOR_RETURNING_ALIVE, Ov002_ResolveRecoverGraveTargets, 0,
      Ov002_CanActivateWithListableCard, 0, Ov002_ChooseListTarget },
    { READY_FOR_INTERCEPTING, Ov002_ResolveSetTargetFaceDownDefence,
      Ov002_FitsSlotFaceUpTargetByCardRule, Ov002_CanActivateTurnMonsterFaceDown, 0,
      Ov002_ChooseFieldTarget },
    { A_FEINT_PLAN, Ov002_ResolveApplyTurnPlayerEffect, 0, Ov002_CanActivateAFeintPlan, 0, 0 },
    { THE_DRAGONS_BEAD, Ov002_ResolveTheDragonsBead, 0, Ov002_CanActivateTheDragonsBead,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { A_WINGBEAT_OF_GIANT_DRAGON, Ov002_ResolveAWingbeatOfGiantDragon,
      Ov002_FitsSlotAWingbeatOfGiantDragon, Ov002_CanActivateAWingbeatOfGiantDragon, 0, 0 },
    { DRAGONS_GUNFIRE, Ov002_ResolveDragonsGunfire, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateDragonsGunfire, Ov002_StartChooseEffectAndPayCost,
      Ov002_ChooseFieldTargetForOptionTwo },
    { STAMPING_DESTRUCTION, Ov002_ResolveStampingDestruction, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateWithFaceUpDragon, 0, Ov002_ChooseFieldTarget },
    { SUPER_REJUVENATION, Ov002_ResolveApplyPlayerEffect, 0, 0, 0, 0 },
    { BURST_BREATH, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotBurstBreath, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { EMERGENCY_PROVISIONS, Ov002_ResolveLifePointChanges, Ov002_FitsSlotEmergencyProvisions,
      Ov002_CanActivateExceptSpellTrapTableEvent, Ov002_StartEmergencyProvisions, 0 },
    { DRAGGED_DOWN_INTO_THE_GRAVE, Ov002_ResolveDraggedDownIntoTheGrave, 0,
      Ov002_CanActivateDraggedDownIntoTheGrave, 0, 0 },
    { SPELL_REPRODUCTION, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateSpellReproduction,
      Ov002_StartSpellReproduction, Ov002_ChooseListTarget },
    { SHRINK, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { CESTUS_OF_DAGLA, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { DE_SPELL_GERM_WEAPON, Ov002_ResolveDeSpellGermWeapon, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateWithCardsInOpposingDeck, Ov002_StartDeSpellGermWeapon, 0 },
    { EXCHANGE_OF_THE_SPIRIT, Ov002_ResolveExchangeOfTheSpirit, 0,
      Ov002_CanActivateWithRequiredGraveCount, Ov002_StartPayLifePoints, 0 },
    { BLAST_HELD_BY_A_TRIBUTE, Ov002_ResolveBlastHeldByATribute, Ov002_FitsSlotBlastHeldByATribute,
      Ov002_CanActivateBlastHeldByATribute, 0, 0 },
    { SILENT_FIEND, Ov002_ResolveSilentFiend, 0, Ov002_CanActivateSpecialSummonFromList, 0,
      Ov002_ChooseListTarget },
    { FENGSHENG_MIRROR, Ov002_ResolveFengshengMirror, 0, Ov002_CanActivateWithCardsInOpposingHand,
      0, 0 },
    { HEART_OF_CLEAR_WATER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { A_LEGENDARY_OCEAN, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { FUSION_SWORD_MURASAME_BLADE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SMOKE_GRENADE_OF_THE_THIEF, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { THE_SECRET_OF_THE_BANDIT, Ov002_ResolveCalculateTargetStatEffect,
      Ov002_FitsSlotFaceUpMonsterTarget, Ov002_CanActivateInMainPhaseOne, 0,
      Ov002_ChooseFieldTarget },
    { AFTER_THE_STRUGGLE, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateInMainPhaseOne, 0,
      0 },
    { MAGIC_REFLECTOR, Ov002_ResolveMagicReflector, Ov002_FitsSlotMagicReflector, 0, 0,
      Ov002_ChooseFieldTarget },
    { BLAST_WITH_CHAIN, Ov002_ResolveBlastWithChain, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { DISAPPEAR, Ov002_ResolveRemoveGraveTargets, 0, Ov002_CanActivateRemoveFromOpposingGrave, 0,
      Ov002_ChooseGraveRemovalTargets },
    { BUBBLE_CRASH, Ov002_ResolveBubbleCrash, 0, Ov002_CanActivateBubbleCrash, 0, 0 },
    { ROYAL_OPPRESSION, Ov002_ResolveRoyalOppression, 0, Ov002_CanActivateRoyalOppression,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { BOTTOMLESS_TRAP_HOLE, Ov002_ResolveBottomlessTrapHole, Ov002_FitsSlotOpposingSummonEvent, 0,
      0, Ov002_ChooseMarkFittingSummonSlots },
    { NUTRIENT_Z, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateNutrientZ, 0, 0 },
    { DROP_OFF, Ov002_ResolveDropOff, 0, Ov002_CanActivateDropOff, 0, 0 },
    { FIEND_COMEDIAN, Ov002_ResolveFiendComedian, 0, Ov002_CanActivateFiendComedian, 0, 0 },
    { LAST_TURN, Ov002_ResolveLastTurn, Ov002_FitsSlotOwnAffectedMonster,
      Ov002_CanActivateLastTurn, 0, 0 },
    { BOOK_OF_LIFE, Ov002_ResolveBookOfLife, 0, Ov002_CanActivateBookOfLife, 0,
      Ov002_ChooseBookOfLife },
    { BOOK_OF_TAIYOU, Ov002_ResolveBookOfTaiyou, Ov002_FitsSlotFaceDownMonster, 0, 0,
      Ov002_ChooseFieldTarget },
    { BOOK_OF_MOON, Ov002_ResolveSetTargetFaceDownDefence, Ov002_FitsSlotTurnMonsterFaceDown,
      Ov002_CanActivateTurnMonsterFaceDown, 0, Ov002_ChooseFieldTarget },
    { TIMIDITY, Ov002_ResolveTimidity, 0, 0, 0, 0 },
    { PYRAMID_ENERGY, Ov002_ResolveApplyCalculatedMonsterEffects,
      Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0, Ov002_ChoosePyramidEnergy },
    { TUTAN_MASK, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { ORDEAL_OF_A_TRAVELER, Ov002_ResolveOrdealOfATraveler, 0, Ov002_CanActivateOrdealOfATraveler,
      0, 0 },
    { CURSE_OF_ROYAL, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      0, 0 },
    { NEEDLE_CEILING, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, Ov002_CanActivateNeedleCeiling, 0, 0 },
    { STATUE_OF_THE_WICKED, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { DARK_COFFIN, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { TRAP_DUSTSHOOT, Ov002_ResolveTrapDustshoot, 0, Ov002_CanActivateTrapDustshoot, 0, 0 },
    { RECKLESS_GREED, Ov002_ResolveRecklessGreed, 0, 0, 0, 0 },
    { TOON_DEFENSE, Ov002_ResolveLinkSelfToBattleSlot, 0, Ov002_CanActivateToonDefense, 0, 0 },
    { TOON_TABLE_OF_CONTENTS, Ov002_ResolveAddDeckChoiceToHand, 0,
      Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { CARD_OF_SANCTITY, Ov002_ResolveDrawCards, 0, Ov002_CanActivateCardOfSanctity,
      Ov002_StartCardOfSanctity, 0 },
    { DARK_DESIGNATOR, Ov002_ResolveDarkDesignator, 0, Ov002_CanActivateWithCardsInOpposingDeck, 0,
      Ov002_ChooseDeclaredCardName },
    { SPELL_OF_PAIN, Ov002_ResolveChangeAnsweredEffect, 0, Ov002_CanActivateSpellOfPain, 0, 0 },
    { HIDDEN_SOLDIERS, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateHiddenSoldiers, 0,
      0 },
    { CALAMITY_OF_THE_WICKED, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotDestroyAllOtherSpellTraps, Ov002_CanActivateOnOpposingAttack, 0, 0 },
    { MONSTER_RELIEF, Ov002_ResolveMonsterRelief, Ov002_FitsSlotOwnMonsterTarget,
      Ov002_CanActivateMonsterRelief, 0, Ov002_ChooseFieldTarget },
    { MACHINE_DUPLICATION, Ov002_ResolveSummonMatchingDeckCopies,
      Ov002_FitsSlotOwnFaceUpTargetByTypeOrId, Ov002_CanActivateSummonWithNonemptyDeck, 0,
      Ov002_ChooseFieldTarget },
    { ENEMY_CONTROLLER, Ov002_ResolveEnemyController, Ov002_FitsSlotEnemyController, 0,
      Ov002_StartChooseEffectAndPayCost, Ov002_ChooseFieldTarget },
    { REASONING, Ov002_ResolveReasoning, 0, Ov002_CanActivateReasoning, 0, 0 },
    { DIFFERENT_DIMENSION_CAPSULE, Ov002_ResolveDifferentDimensionCapsule, 0,
      Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { NECROVALLEY, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { BUSTER_RANCHER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { HIEROGLYPH_LITHOGRAPH, Ov002_ResolveHieroglyphLithograph, 0, 0, Ov002_StartPayLifePoints, 0 },
    { TERRAFORMING, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithCardsInOwnDeck, 0,
      0 },
    { METAMORPHOSIS, Ov002_ResolveSummonFusionChoice, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSpecialSummonByTribute, Ov002_StartSelectAndTributeMonster, 0 },
    { ROYAL_TRIBUTE, Ov002_ResolveRoyalTribute, 0, Ov002_CanActivateRoyalTribute, 0, 0 },
    { REVERSAL_QUIZ, Ov002_ResolveReversalQuiz, 0, Ov002_CanActivateReversalQuiz,
      Ov002_StartReversalQuiz, 0 },
    { CURSE_OF_AGING, Ov002_ResolveApplyKindTwoToFittingSlots,
      Ov002_FitsSlotOpposingFaceUpGroupEffect, Ov002_CanActivateWithDiscardCost,
      Ov002_StartDiscardCost, 0 },
    { BARREL_BEHIND_THE_DOOR, Ov002_ResolveChangeAnsweredEffect, 0,
      Ov002_CanActivateReplyToEffectDamage, 0, 0 },
    { RAIGEKI_BREAK, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherCardTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { DISTURBANCE_STRATEGY, Ov002_ResolveShuffleHandAndRedraw, 0,
      Ov002_CanActivateWithCardsInOpposingHand, 0, 0 },
    { TRAP_OF_BOARD_ERASER, Ov002_ResolveChangeAnsweredEffect, 0,
      Ov002_CanActivateReplyToEffectDamage, 0, 0 },
    { RITE_OF_SPIRIT, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, 0,
      Ov002_ChooseListTarget },
    { NON_AGGRESSION_AREA, Ov002_ResolveApplyEffectToOpponent, 0,
      Ov002_CanActivateNonAggressionArea, Ov002_StartDiscardCost, 0 },
    { D_TRIBE, Ov002_ResolveApplyCalculatedMonsterEffects, Ov002_FitsSlotOwnFaceUpGroupEffect, 0,
      0, 0 },
    { ROPE_OF_SPIRIT, Ov002_ResolveSummonFilteredDeckChoice, 0, Ov002_CanActivateRopeOfSpirit,
      Ov002_StartPayLifePoints, 0 },
    { INTERDIMENSIONAL_MATTER_TRANSPORTER, Ov002_ResolveTemporarilyRemoveMonster,
      Ov002_FitsSlotOwnFaceUpMonsterTarget, 0, 0, Ov002_ChooseFieldTarget },
    { 0x15c6, Ov002_ResolveSummonTargetStatCopy, 0, Ov002_CanActivateOnOpposingSummonWithSpace, 0,
      Ov002_ChooseStoreEventSlotCopy },
    { COST_DOWN, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateWithDiscardCost,
      Ov002_StartDiscardCost, 0 },
    { 0x15e1, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { DEMOTION, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { COMBINATION_ATTACK, Ov002_ResolveCombinationAttack, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateCombinationAttack, 0, Ov002_ChooseFieldTarget },
    { AUTONOMOUS_ACTION_UNIT, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { POISON_OF_THE_OLD_MAN, Ov002_ResolveLifePointChanges, 0, 0,
      Ov002_StartChooseEffectAndPayCost, 0 },
    { ANTE, Ov002_ResolveAnte, 0, Ov002_CanActivateWithCardsInBothHands, 0, 0 },
    { DARK_CORE, Ov002_ResolveRemoveTargetFromPlay, Ov002_FitsSlotFaceUpMonsterTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { RAREGOLD_ARMOR, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { 0x15eb, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseEquipTarget },
    { TRIBUTE_DOLL, Ov002_ResolveSpecialSummonFromHand, Ov002_FitsSlotTributeDoll,
      Ov002_CanActivateSummonByHandEntry, Ov002_StartChooseOneTribute, 0 },
    { 0x15ef, Ov002_ResolveDestroyAndSendHandToGrave, Ov002_FitsSlotOpposingAffectedCard,
      Ov002_CanActivateWithThreeSpecificCards, 0, 0 },
    { THUNDER_OF_RULER, Ov002_ResolveApplyTurnPlayerEffect, 0, Ov002_CanActivateThunderOfRuler, 0,
      0 },
    { SPELL_SHIELD_TYPE_8, Ov002_ResolveNegateAndDestroyEffect, 0,
      Ov002_CanActivateSpellTrapResponse, Ov002_StartChooseEffectAndPayCost, 0 },
    { METEORAIN, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateMeteorain, 0, 0 },
    { PINEAPPLE_BLAST, Ov002_ResolvePineappleBlast, 0, Ov002_CanActivatePineappleBlast, 0, 0 },
    { SECRET_BARREL, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateSecretBarrel, 0, 0 },
    { 0x15f5, Ov002_ResolveSummonUsingTargetStats, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateSummonOnOpposingTurn, 0, Ov002_ChooseFieldTarget },
    { FORMATION_UNION, Ov002_ResolveFormationUnion, Ov002_FitsSlotFormationUnion,
      Ov002_CanActivateFormationUnion, Ov002_StartChooseEffectAndPayCost,
      Ov002_ChooseFormationUnion },
    { ADHESION_TRAP_HOLE, Ov002_ResolveMarkFittingMonsterSlots, Ov002_FitsSlotOpposingSummonEvent,
      0, 0, Ov002_ChooseMarkFittingSummonSlots },
    { DIFFUSION_WAVE_MOTION, Ov002_ResolveDiffusionWaveMotion,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, Ov002_CanActivateDiffusionWaveMotion,
      Ov002_StartPayLifePoints, Ov002_ChooseFieldTarget },
    { FIENDS_SANCTUARY, Ov002_ResolveSummonSingleToken, 0, Ov002_CanActivateFiendsSanctuary, 0, 0 },
    { PITCH_BLACK_POWER_STONE, Ov002_ResolvePitchBlackPowerStone, Ov002_FitsSlotSpellCounterTarget,
      Ov002_CanActivatePitchBlackPowerStone, Ov002_StartPitchBlackPowerStone,
      Ov002_ChoosePitchBlackPowerStone },
    { BIG_BANG_SHOT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { GATHER_YOUR_MIND, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateGatherYourMind,
      Ov002_StartGatherYourMind, 0 },
    { EMBLEM_OF_DRAGON_DESTROYER, Ov002_ResolveEmblemOfDragonDestroyer, 0,
      Ov002_CanActivateWithDeckOrListEntry, 0, 0 },
    { JAR_ROBBER, Ov002_ResolveBlockEffectAndApplyFollowUp, 0, Ov002_CanActivateSpellTrapResponse,
      0, 0 },
    { MY_BODY_AS_A_SHIELD, Ov002_ResolveNegateAndDestroyEffect, 0,
      Ov002_CanActivateMyBodyAsAShield, Ov002_StartPayLifePoints, 0 },
    { PIGEONHOLING_BOOKS_OF_SPELL, Ov002_ResolveReorderDeckTop, 0,
      Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { MEGA_TON_MAGICAL_CANNON, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotOpposingAffectedCard, Ov002_CanActivateMegaTonMagicalCannon,
      Ov002_StartChooseSpellCountersToSpend, 0 },
    { EXHAUSTING_SPELL, Ov002_ResolveExhaustingSpell, 0, Ov002_CanActivateExhaustingSpell, 0, 0 },
    { HIDDEN_BOOK_OF_SPELL, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0,
      Ov002_CanActivateHiddenBookOfSpell, 0, Ov002_ChooseMultipleListTargets },
    { MIRACLE_RESTORING, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateMiracleRestoring,
      Ov002_StartChooseSpellCountersToSpend, Ov002_ChooseListTarget },
    { DISARMAMENT, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotCardAttachedToMonster, 0, 0, 0 },
    { ANTI_SPELL, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartChooseSpellCountersToSpend, 0 },
    { THE_SPELL_ABSORBING_LIFE, Ov002_ResolveFlipAndCountEffectMonsters, 0,
      Ov002_CanActivateRevealOrCountEffectMonsters, 0, 0 },
    { METAL_REFLECT_SLIME, Ov002_ResolvePlaceTrapAsMonster, 0, Ov002_CanActivateSummonTrapMonster,
      0, 0 },
    { EXCAVATION_OF_MAGE_STONES, Ov002_ResolveRecoverGraveTargets, 0,
      Ov002_CanActivateListWithDiscard, Ov002_StartDiscardCost, Ov002_ChooseListTarget },
    { SHINATOS_ARK, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x165a, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSummonWithPlayerMark, 0, 0 },
    { CONTRACT_WITH_EXODIA, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateContractWithExodia, 0, 0 },
    { BUTTERFLY_DAGGER_ELMA, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { SHOOTING_STAR_BOW_CEAL, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { GRAVITY_AXE_GRARL, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { WICKED_BREAKING_FLAMBERGE_BAOU, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithHandSendCost, Ov002_StartSendHandCost, Ov002_ChooseEquipTarget },
    { ROD_OF_SILENCE_KAY_EST, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithHandSendCost, Ov002_StartSendHandCost, Ov002_ChooseEquipTarget },
    { ROD_OF_THE_MINDS_EYE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { FAIRY_OF_THE_SPRING, Ov002_ResolveFairyOfTheSpring, 0, Ov002_CanActivateWithListableCard, 0,
      Ov002_ChooseListTarget },
    { TOKEN_THANKSGIVING, Ov002_ResolveDestroyAndCountForLifeChange, Ov002_FitsSlotAffectedToken,
      0, 0, 0 },
    { DIFFERENT_DIMENSION_GATE, Ov002_ResolveDifferentDimensionGate, Ov002_FitsSlotMonsterTarget,
      Ov002_CanActivateWithTargetsOnBothSides, 0, Ov002_ChooseOneTargetEachSide },
    { STAUNCH_DEFENDER, Ov002_ResolveStaunchDefender, Ov002_FitsSlotOwnFaceUpTargetByTypeOrId,
      Ov002_CanActivateOnOpposingAttack, 0, Ov002_ChooseFieldTarget },
    { OJAMA_TRIO, Ov002_ResolveOjamaTrio, 0, Ov002_CanActivateOjamaTrio, 0, 0 },
    { ARSENAL_ROBBER, Ov002_ResolveSendDeckChoiceToGrave, 0,
      Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { SKILL_DRAIN, Ov002_ResolveSkillDrain, 0, 0, Ov002_StartPayLifePoints, 0 },
    { REALLY_ETERNAL_REST, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0, 0, 0 },
    { SOUL_TAKER, Ov002_ResolveSoulTaker, Ov002_FitsSlotOpposingFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { MAGICAL_DIMENSION, Ov002_ResolveMagicalDimension, Ov002_FitsSlotMagicalDimension,
      Ov002_CanActivateMagicalDimension, 0, 0 },
    { JUDGMENT_OF_PHARAOH, Ov002_ResolveApplyOpponentEffectWithValue, 0,
      Ov002_CanActivateJudgmentOfPharaoh, Ov002_StartChooseEffectAndPayCost, 0 },
    { YU_JO_FRIENDSHIP, Ov002_ResolveYuJoFriendship, 0, 0, 0, 0 },
    { UNITY, Ov002_ResolveUnity, Ov002_FitsSlotOwnFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x167d, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotFaceUpTributeForSummon,
      Ov002_CanActivateSummonFromDeckOrList, Ov002_StartSelectAndTributeMonster, 0 },
    { SAGES_STONE, Ov002_ResolveSummonNamedListChoice, 0, Ov002_CanActivateSummonWithNamedAlly, 0,
      0 },
    { 0x1697, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { CONTRACT_WITH_THE_ABYSS, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x1699, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { FALLING_DOWN, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithFreeMonsterZone, 0, Ov002_ChooseEquipTarget },
    { 0x169b, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotTributeOrFollowUpTarget,
      Ov002_CanActivateInMainPhaseOne, Ov002_StartSelectAndTributeMonster,
      Ov002_ChooseFieldTarget },
    { FINAL_COUNTDOWN, Ov002_ResolveFinalCountdown, 0, 0, Ov002_StartPayLifePoints, 0 },
    { MUSTERING_OF_THE_DARK_SCORPIONS, Ov002_ResolveSummonDistinctDarkScorpions, 0,
      Ov002_CanActivateSummonWithNamedAlly, 0, 0 },
    { PANDEMONIUM, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { ALTAR_FOR_TRIBUTE, Ov002_ResolveLifePointChanges, Ov002_FitsSlotOwnTokenOrSendableMonster,
      Ov002_CanActivateExceptSpellTrapTableEvent, Ov002_StartSelectAndSendSlot, 0 },
    { FROZEN_SOUL, Ov002_ResolveFrozenSoul, 0, Ov002_CanActivateFrozenSoul, 0, 0 },
    { BATTLE_SCARRED, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0,
      0, Ov002_ChooseFieldTarget },
    { DARK_SCORPION_COMBINATION, Ov002_ResolveApplyKindTwoToFittingSlots,
      Ov002_FitsSlotOwnFaceUpGroupEffect, Ov002_CanActivateWithAllFiveDarkScorpions, 0, 0 },
    { ARCHFIEND_S_ROAR, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList,
      Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { DICE_RE_ROLL, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateDiceReRoll, 0, 0 },
    { SPELL_VANISHING, Ov002_ResolveSpellVanishing, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartDiscardCost, 0 },
    { SAKURETSU_ARMOR, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSakuretsuArmor,
      Ov002_CanActivateOnOpposingAttack, 0, Ov002_ChooseAttackingSlot },
    { RAY_OF_HOPE, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0,
      Ov002_CanActivateWithTwoOrMoreListableCards, 0, Ov002_ChooseMultipleListTargets },
    { FUHMA_SHURIKEN, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { WILD_NATURE_S_RELEASE, Ov002_ResolveCalculateTargetStatEffect,
      Ov002_FitsSlotFaceUpTargetByCardRule, 0, 0, Ov002_ChooseFieldTarget },
    { OJAMA_DELTA_HURRICANE, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingAffectedCard,
      Ov002_CanActivateOjamaDeltaHurricane, 0, 0 },
    { CHAOS_END, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyAllMonsters,
      Ov002_CanActivateChaosEnd, 0, 0 },
    { CHAOS_GREED, Ov002_ResolveDrawCards, 0, Ov002_CanActivateChaosGreed, 0, 0 },
    { D_D_DESIGNATOR, Ov002_ResolveDDDesignator, 0, Ov002_CanActivateWithCardsInBothHands, 0,
      Ov002_ChooseDeclaredCardName },
    { PRIMAL_SEED, Ov002_ResolveRecoverRemovedTargets, 0, Ov002_CanActivatePrimalSeed, 0,
      Ov002_ChooseMultipleListTargets },
    { THUNDER_CRASH, Ov002_ResolveDestroyAndCountForLifeChange, Ov002_FitsSlotOwnAffectedMonster,
      0, 0, 0 },
    { DIMENSION_DISTORTION, Ov002_ResolveSummonRemovedTarget, 0,
      Ov002_CanActivateDimensionDistortion, 0, Ov002_ChooseListTarget },
    { RELOAD, Ov002_ResolveShuffleHandAndRedraw, 0, Ov002_CanActivateWithOtherHandCard, 0, 0 },
    { BIG_BURN, Ov002_ResolveBigBurn, 0, Ov002_CanActivateBigBurn, 0, 0 },
    { BLASTING_THE_RUINS, Ov002_ResolveLifePointChanges, 0,
      Ov002_CanActivateWithRequiredGraveCount, 0, 0 },
    { CURSED_SEAL_OF_THE_FORBIDDEN_SPELL, Ov002_ResolveCursedSealOfTheForbiddenSpell, 0,
      Ov002_CanActivateSpellTrapResponse, Ov002_StartCursedSealOfTheForbiddenSpell, 0 },
    { SPATIAL_COLLAPSE, Ov002_ResolveSpatialCollapse, 0, Ov002_CanActivateSpatialCollapse, 0, 0 },
    { CHAIN_DISAPPEARANCE, Ov002_ResolveChainDisappearance, Ov002_FitsSlotChainDisappearance, 0, 0,
      Ov002_ChooseMarkFittingSummonSlots },
    { ZERO_GRAVITY, Ov002_ResolveSwitchFittingPositions, Ov002_FitsSlotFaceUpGroupEffect, 0, 0, 0 },
    { DARK_MIRROR_FORCE, Ov002_ResolveDarkMirrorForce, Ov002_FitsSlotOpposingDefenceMonster,
      Ov002_CanActivateOnOpposingAttack, 0, 0 },
    { ENERGY_DRAIN, Ov002_ResolveCalculateTargetStatEffect, Ov002_FitsSlotOwnFaceUpMonsterTarget,
      Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseFieldTarget },
    { GRYPHONS_FEATHER_DUSTER, Ov002_ResolveDestroyAndCountForLifeChange,
      Ov002_FitsSlotGryphonsFeatherDuster, 0, 0, 0 },
    { STRAY_LAMBS, Ov002_ResolveSummonSheepOrLambTokens, 0,
      Ov002_CanActivateSummonSheepOrLambTokens, Ov002_StartAddPlayerEffectForCopy, 0 },
    { SMASHING_GROUND, Ov002_ResolveDestroyByExtremeStat, Ov002_FitsSlotSmashingGround, 0, 0, 0 },
    { DIMENSION_FUSION, Ov002_ResolveDimensionFusion, 0, Ov002_CanActivateDimensionFusion,
      Ov002_StartPayLifePoints, 0 },
    { DEDICATION_THROUGH_LIGHT_AND_DARKNESS, Ov002_ResolveSummonNamedListChoice,
      Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSummonFromDeckOrList,
      Ov002_StartSelectAndTributeMonster, 0 },
    { SALVAGE, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithTwoListableCards, 0,
      Ov002_ChooseMultipleListTargets },
    { ULTRA_EVOLUTION_PILL, Ov002_ResolveSpecialSummonFromHand,
      Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSummonByHandEntry,
      Ov002_StartSelectAndTributeMonster, 0 },
    { EARTH_CHANT, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { JADE_INSECT_WHISTLE, Ov002_ResolveJadeInsectWhistle, 0,
      Ov002_CanActivateWithCardsInOpposingDeck, 0, 0 },
    { DESTRUCTION_RING, Ov002_ResolveDestroyAndDamageBoth, Ov002_FitsSlotOwnFaceUpMonsterTarget, 0,
      0, Ov002_ChooseFieldTarget },
    { FIENDS_HAND_MIRROR, Ov002_ResolveRedirectEffectTarget, 0, Ov002_CanActivateFiendsHandMirror,
      0, Ov002_ChooseReplacementEffectTarget },
    { COMPULSORY_EVACUATION_DEVICE, Ov002_ResolveReturnTargetToHand, Ov002_FitsSlotMonsterTarget,
      0, 0, Ov002_ChooseFieldTarget },
    { A_HERO_EMERGES, Ov002_ResolveAHeroEmerges, 0, Ov002_CanActivateAHeroEmerges, 0, 0 },
    { SELF_DESTRUCT_BUTTON, Ov002_ResolveSelfDestructButton, 0,
      Ov002_CanActivateSelfDestructButton, 0, 0 },
    { DNA_TRANSPLANT, 0, 0, 0, 0, Ov002_ChooseAttribute },
    { TRAP_JAMMER, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { 0x172f, Ov002_ResolvePlaceTrapAsMonster, 0, Ov002_CanActivateSummonTrapMonster, 0, 0 },
    { SIXTH_SENSE, Ov002_ResolveSixthSense, 0, Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { OPTI_CAMOUFLAGE_ARMOR, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MYSTIK_WOK, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithTributableMonster,
      Ov002_StartMystikWok, 0 },
    { BURST_STREAM_OF_DESTRUCTION, Ov002_ResolveBurstStreamOfDestruction,
      Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateWithUnmarkedNamedDragon, 0, 0 },
    { MONSTER_GATE, Ov002_ResolveMonsterGate, 0, Ov002_CanActivateMonsterGate,
      Ov002_StartChooseOneTribute, 0 },
    { THE_SANCTUARY_IN_THE_SKY, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { EARTHQUAKE, Ov002_ResolveEarthquake, Ov002_FitsSlotEarthquake, 0, 0, 0 },
    { 0x1760, 0, 0, Ov002_CanActivateWithRequiredFaceUpAlly, 0, 0 },
    { GOBLIN_THIEF, Ov002_ResolveLifePointChanges, 0, 0, 0, 0 },
    { MICRO_RAY, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { LIGHT_OF_JUDGMENT, Ov002_ResolveLightOfJudgment, Ov002_FitsSlotOpposingAffectedCard,
      Ov002_CanActivateLightOfJudgment, Ov002_StartChooseAndDiscardHandCard, 0 },
    { 0x1765, 0, 0, Ov002_CanActivateWithRequiredFaceUpAlly, 0, 0 },
    { WALL_OF_REVEALING_LIGHT, 0, 0, 0, Ov002_StartWallOfRevealingLight, 0 },
    { SOLAR_RAY, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateSolarRay, 0, 0 },
    { NINJITSU_ART_OF_TRANSFORMATION, Ov002_ResolveNinjitsuArtOfTransformation,
      Ov002_FitsSlotFaceUpTributeForSummon, Ov002_CanActivateNinjitsuArtOfTransformation,
      Ov002_StartSelectAndTributeMonster, 0 },
    { BECKONING_LIGHT, Ov002_ResolveBeckoningLight, 0, Ov002_CanActivateBeckoningLight, 0, 0 },
    { DRAINING_SHIELD, Ov002_ResolveUseAttackerAttackForLifePoints, 0,
      Ov002_CanActivateTargetAttacker, 0, Ov002_ChooseAttackingSlot },
    { ARMOR_BREAK, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { SHIELD_CRASH, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyDefenceMonster, 0, 0,
      Ov002_ChooseFieldTarget },
    { CORPSE_OF_YATA_GARASU, Ov002_ResolveDrawCards, Ov002_FitsSlotCorpseOfYataGarasu,
      Ov002_CanActivateCorpseOfYataGarasu, Ov002_StartChooseEffectAndPayCost, 0 },
    { EARTHBOUND_SPIRITS_INVITATION, Ov002_ResolveApplyKindFourPlayerEffect, 0,
      Ov002_CanActivateEarthboundSpiritsInvitation, 0, 0 },
    { SPECIAL_HURRICANE, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotSpecialSummonedMonster,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, 0 },
    { ORDER_TO_CHARGE, Ov002_ResolveTributeTargetThenDestroy,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, Ov002_CanActivateOrderToCharge, 0,
      Ov002_ChooseFieldTarget },
    { SWORD_OF_THE_SOUL_EATER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseSwordOfTheSoulEater },
    { SOUL_REVERSAL, Ov002_ResolveReturnGraveChoiceToDeck, 0, Ov002_CanActivateWithListableCard, 0,
      Ov002_ChooseListTarget },
    { CARD_7, Ov002_ResolveCard7, Ov002_FitsSlotCard7, Ov002_CanActivateCard7, 0, 0 },
    { ENCHANTING_FITTING_ROOM, Ov002_ResolveEnchantingFittingRoom, 0,
      Ov002_CanActivateEnchantingFittingRoom, Ov002_StartPayLifePoints, 0 },
    { THE_LAW_OF_THE_NORMAL, Ov002_ResolveTheLawOfTheNormal, Ov002_FitsSlotTheLawOfTheNormal,
      Ov002_CanActivateTheLawOfTheNormal, 0, 0 },
    { DARK_MAGIC_ATTACK, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDestroyOpposingSpellTraps,
      Ov002_CanActivateWithDarkMagician, 0, 0 },
    { DELTA_ATTACKER, Ov002_ResolveApplyKindTwoToFittingSlots, Ov002_FitsSlotDeltaAttacker,
      Ov002_CanActivateInMainPhaseOne, 0, 0 },
    { THOUSAND_ENERGY, Ov002_ResolveApplyToFittingSlotsAndPlayer,
      Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0, 0 },
    { TRIANGLE_POWER, Ov002_ResolveApplyToFittingSlotsAndPlayer,
      Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0, 0 },
    { THE_THIRD_SARCOPHAGUS, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { THE_SECOND_SARCOPHAGUS, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { DORA_OF_FATE, Ov002_ResolveDoraOfFate, Ov002_FitsSlotOpposingTargetByLevelOrCounter,
      Ov002_CanActivateDoraOfFate, 0, Ov002_ChooseFieldTarget },
    { CURSE_OF_ANUBIS, Ov002_ResolveCurseOfAnubis, Ov002_FitsSlotFaceUpGroupEffect, 0, 0, 0 },
    { DESERT_SUNLIGHT, Ov002_ResolveDesertSunlight, Ov002_FitsSlotDesertSunlight, 0, 0, 0 },
    { SOUL_RESURRECTION, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, 0, Ov002_ChooseListTarget },
    { ORDER_TO_SMASH, Ov002_ResolveTributeTargetThenDestroy,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, Ov002_CanActivateOrderToSmash, 0,
      Ov002_ChooseFieldTarget },
    { RETURN_FROM_THE_DIFFERENT_DIMENSION, Ov002_ResolveSummonMultipleListChoices, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, 0 },
    { INFERNO_TEMPEST, Ov002_ResolveInfernoTempest, 0, Ov002_CanActivateInfernoTempest, 0, 0 },
    { DARK_FACTORY_OF_MASS_PRODUCTION, Ov002_ResolveRecoverGraveTargets, 0,
      Ov002_CanActivateWithTwoListableCards, 0, Ov002_ChooseMultipleListTargets },
    { HAMMER_SHOT, Ov002_ResolveDestroyByExtremeStat, Ov002_FitsSlotHammerShot, 0, 0, 0 },
    { MIND_WIPE, Ov002_ResolveShuffleHandAndRedraw, 0, Ov002_CanActivateMindWipe, 0, 0 },
    { ABYSSAL_DESIGNATOR, Ov002_ResolveAbyssalDesignator, 0, Ov002_CanActivateAbyssalDesignator,
      Ov002_StartPayLifePoints, Ov002_ChooseAbyssalDesignator },
    { LEVEL_UP, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotLevelUp,
      Ov002_CanActivateLevelUp, Ov002_StartSelectAndSendSlot, 0 },
    { INFERNO_FIRE_BLAST, Ov002_ResolveInfernoFireBlast, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateWithUnmarkedNamedDragon, 0, Ov002_ChooseFieldTarget },
    { THE_GRAVEYARD_IN_THE_FOURTH_DIMENSION, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0,
      Ov002_CanActivateWithTwoOrMoreListableCards, 0, Ov002_ChooseMultipleListTargets },
    { BIG_WAVE_SMALL_WAVE, Ov002_ResolveBigWaveSmallWave, Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0,
      0 },
    { FUSION_WEAPON, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { RITUAL_WEAPON, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { TAUNT, Ov002_ResolveApplyTurnTargetEffect, Ov002_FitsSlotTargetableOwnMonster,
      Ov002_CanActivateTaunt, 0, Ov002_ChooseFieldTarget },
    { ABSOLUTE_END, Ov002_ResolveApplyTurnPlayerEffect, 0,
      Ov002_CanActivateDuringEnemyTurnThroughBattle, 0, 0 },
    { NINJITSU_ART_OF_DECOY, Ov002_ResolveLinkTargetToSource,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0, 0, Ov002_ChooseFieldTarget },
    { HEAVY_SLUMP, Ov002_ResolveHeavySlump, 0, Ov002_CanActivateHeavySlump, 0, 0 },
    { MIND_CRUSH, Ov002_ResolveDiscardDeclaredNameOrRandom, 0,
      Ov002_CanActivateWithCardsInBothHands, 0, Ov002_ChooseDeclaredCardName },
    { CEMETARY_BOMB, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateCemetaryBomb, 0,
      Ov002_ChooseOpponent },
    { HALLOWED_LIFE_BARRIER, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateWithDiscardCost,
      Ov002_StartDiscardCost, 0 },
    { STRONGHOLD_THE_MOVING_FORTRESS, Ov002_ResolvePlaceTrapAsMonster, 0,
      Ov002_CanActivateSummonTrapMonster, 0, 0 },
    { TRICKYS_MAGIC_4, Ov002_ResolveSummonTokens, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateTrickysMagic4, Ov002_StartSelectAndSendSlot, 0 },
    { SHATTERED_AXE, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotTargetableFaceUpMonster, 0, 0,
      Ov002_ChooseFieldTarget },
    { SEALED_GOLD_COFFER, Ov002_ResolveSealedGoldCoffer, 0, Ov002_CanActivateWithCardsInOwnDeck, 0,
      0 },
    { MAGICIANS_CIRCLE, Ov002_ResolveMagiciansCircle, 0, Ov002_CanActivateMagiciansCircle, 0, 0 },
    { MAGICIANS_UNITE, Ov002_ResolveMagiciansUnite, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateMagiciansUnite, 0, Ov002_ChooseFieldTarget },
    { SERIAL_SPELL, Ov002_ResolveSerialSpell, Ov002_FitsSlotSerialSpell,
      Ov002_CanActivateSerialSpell, Ov002_StartSerialSpell, Ov002_ChooseCopiedSpellTargets },
    { HARPIES_HUNTING_GROUND, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { TRIANGLE_ECSTASY_SPARK, Ov002_ResolveTriangleEcstasySpark, Ov002_FitsSlotFaceUpGroupEffect,
      0, 0, 0 },
    { NECKLACE_OF_COMMAND, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { FLINT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseEquipTarget },
    { BACK_TO_SQUARE_ONE, Ov002_ResolveBackToSquareOne, Ov002_FitsSlotMonsterTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { MONSTER_REINCARNATION, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateListWithDiscard,
      Ov002_StartDiscardCost, Ov002_ChooseListTarget },
    { BALLISTA_OF_RAMPART_SMASHING, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MALICE_DISPERSION, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotMaliceDispersion,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, 0 },
    { DIVINE_WRATH, Ov002_ResolveNegateAndDestroyAcrossAreas, 0, Ov002_CanActivateDivineWrath,
      Ov002_StartDiscardCost, 0 },
    { XING_ZHEN_HU, Ov002_ResolveXingZhenHu, Ov002_FitsSlotXingZhenHu, Ov002_CanActivateXingZhenHu,
      0, Ov002_ChooseDistinctFieldTargets },
    { RARE_METALMORPH, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotLowAtkSummonOrMachine, 0, 0,
      Ov002_ChooseFieldTarget },
    { FRUITS_OF_KOZAKYS_STUDIES, Ov002_ResolveReorderDeckTop, 0,
      Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { MIND_HAXORZ, Ov002_ResolveRevealHiddenCards, Ov002_FitsSlotMindHaxorz,
      Ov002_CanActivateMindHaxorz, Ov002_StartPayLifePoints, 0 },
    { FUH_RIN_KA_ZAN, Ov002_ResolveFuhRinKaZan, 0, Ov002_CanActivateFuhRinKaZan, 0, 0 },
    { PIKERU_S_CIRCLE_OF_ENCHANTMENT, Ov002_ResolveApplyPlayerEffect, 0, 0, 0, 0 },
    { SPELL_PURIFICATION, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotSpellPurification,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, 0 },
    { ASTRAL_BARRIER, Ov002_ResolveLinkSelfToBattleSlot, 0, Ov002_CanActivateAstralBarrier, 0, 0 },
    { COVERING_FIRE, Ov002_ResolveCoveringFire, Ov002_FitsSlotCoveringFire,
      Ov002_CanActivateCoveringFire, 0, Ov002_ChooseFieldTarget },
    { OWNERS_SEAL, Ov002_ResolveOwnersSeal, Ov002_FitsSlotOwnersSeal, 0, 0, 0 },
    { A_FEATHER_OF_THE_PHOENIX, Ov002_ResolveReturnGraveChoiceToDeck, 0,
      Ov002_CanActivateListWithDiscard, Ov002_StartDiscardCost, Ov002_ChooseListTarget },
    { SWORDS_OF_CONCEALING_LIGHT, Ov002_ResolveSwordsOfConcealingLight,
      Ov002_FitsSlotSwordsOfConcealingLight, Ov002_CanActivateWithoutSlotCheck, 0, 0 },
    { 0x187e, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSummonFromDeckOrList, Ov002_StartSelectAndTributeMonster, 0 },
    { CENTRIFUGAL_FIELD, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { FULFILLMENT_OF_THE_CONTRACT, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { RE_FUSION, Ov002_ResolveSummonAndLinkTarget, 0, Ov002_CanActivateSpecialSummonFromList,
      Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { THE_BIG_MARCH_OF_ANIMALS, Ov002_ResolveApplyCalculatedMonsterEffects,
      Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0, 0 },
    { CROSS_COUNTER, Ov002_ResolveApplyKindFourPlayerEffect, 0,
      Ov002_CanActivateOnDefenceExceedingAttack, 0, 0 },
    { PENALTY_GAME, Ov002_ResolvePenaltyGame, 0, Ov002_CanActivatePenaltyGame,
      Ov002_StartChooseEffectAndPayCost, 0 },
    { THREATENING_ROAR, Ov002_ResolveApplyTurnPlayerEffect, 0,
      Ov002_CanActivateDuringEnemyTurnThroughBattle, 0, 0 },
    { PHOENIX_WING_WIND_BLAST, Ov002_ResolveReturnTargetToDeck, Ov002_FitsSlotOpposingCardTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { GOOD_GOBLIN_HOUSEKEEPING, Ov002_ResolveDrawThenReturnHandCard, 0,
      Ov002_CanActivateGoodGoblinHousekeeping, 0, 0 },
    { BEAST_SOUL_SWAP, Ov002_ResolveBeastSoulSwap, Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0, 0,
      Ov002_ChooseFieldTarget },
    { ASSAULT_ON_GHQ, Ov002_ResolveAssaultOnGHQ, Ov002_FitsSlotOwnMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { D_D_DYNAMITE, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateDDDynamite, 0,
      Ov002_ChooseOpponent },
    { DECK_DEVASTATION_VIRUS, Ov002_ResolveVirusDestruction, Ov002_FitsSlotTributeByStats, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { ELEMENTAL_BURST, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingAffectedCard,
      Ov002_CanActivateElementalBurst, Ov002_StartElementalBurst, 0 },
    { FORCED_CEASEFIRE, Ov002_ResolveApplyPlayerZeroEffect, 0, Ov002_CanActivateWithDiscardCost,
      Ov002_StartDiscardCost, 0 },
    { UNION_ATTACK, Ov002_ResolveCalculateTargetStatEffect,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, Ov002_CanActivateInMainPhaseOne, 0,
      Ov002_ChooseFieldTarget },
    { OVERPOWERING_EYE, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateOverpoweringEye, 0, Ov002_ChooseFieldTarget },
    { GIFT_OF_THE_MARTYR, Ov002_ResolveCalculateTargetStatEffect, Ov002_FitsSlotGiftOfTheMartyr,
      Ov002_CanActivateExceptSpellTrapTableEvent, Ov002_StartSelectAndSendSlot,
      Ov002_ChooseFieldTarget },
    { DOUBLE_ATTACK, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateDoubleAttack, Ov002_StartChooseAndDiscardHandCard,
      Ov002_ChooseFieldTarget },
    { BATTERY_CHARGER, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList,
      Ov002_StartPayLifePoints, Ov002_ChooseListTarget },
    { 0x18cd, Ov002_ResolveApplyKindTwoToFittingSlots, Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0,
      0 },
    { DORIADOS_BLESSING, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x18cf, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x18d0, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseEquipTarget },
    { NITRO_UNIT, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { IMPENETRABLE_FORMATION, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotTargetableOwnMonster,
      0, 0, Ov002_ChooseFieldTarget },
    { HERO_SIGNAL, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateSummonAfterOwnBattleLoss, 0, 0 },
    { PIKERU_S_SECOND_SIGHT, Ov002_ResolvePikerusSecondSight, 0, 0, 0, 0 },
    { 0x18d6, Ov002_ResolveDeal1000PerSlotThenDestroy, Ov002_FitsSlotOwnFaceUpGroupEffect, 0, 0,
      0 },
    { KOZAKY_S_SELF_DESTRUCT_BUTTON, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { MISPOLYMERIZATION, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotMispolymerization,
      Ov002_CanActivateMispolymerization, 0, 0 },
    { LEVEL_CONVERSION_LAB, Ov002_ResolveLevelConversionLab, 0, Ov002_CanActivateWithMonsterInHand,
      0, 0 },
    { ROCK_BOMBARDMENT, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateRockBombardment,
      Ov002_StartRockBombardment, 0 },
    { TOKEN_FEASTEVIL, Ov002_ResolveDestroyAndCountForLifeChange, Ov002_FitsSlotAffectedToken,
      Ov002_CanActivateTokenFeastevil, 0, 0 },
    { SPELL_STOPPING_STATUTE, Ov002_ResolveNegateAndDestroyEffect, 0,
      Ov002_CanActivateSpellTrapResponse, 0, 0 },
    { ROYAL_SURRENDER, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse,
      0, 0 },
    { POWER_BOND, Ov002_ResolveFusionSummon, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { SKYSCRAPER, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { TRANSCENDENT_WINGS, Ov002_ResolveSummonNamedListChoice,
      Ov002_FitsSlotSendSpecifiedOwnMonster, Ov002_CanActivateTranscendentWings,
      Ov002_StartTranscendentWings, 0 },
    { BUBBLE_SHUFFLE, Ov002_ResolveBubbleShuffle, Ov002_FitsSlotBubbleShuffle,
      Ov002_CanActivateBubbleShuffle, 0, Ov002_ChooseBubbleShuffle },
    { SPARK_BLASTER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { FUSION_RECOVERY, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateRecoverFusionMaterial,
      0, Ov002_ChooseGraveRecoveryWithPolymerization },
    { MIRACLE_FUSION, Ov002_ResolveFusionFromList, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { DRAGONS_MIRROR, Ov002_ResolveFusionFromList, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { SYSTEM_DOWN, Ov002_ResolveSystemDown, Ov002_FitsSlotSystemDown, Ov002_CanActivateSystemDown,
      Ov002_StartPayLifePoints, 0 },
    { DES_CROAKING, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOpposingAffectedCard,
      Ov002_CanActivateDesCroaking, 0, 0 },
    { POT_OF_GENEROSITY, Ov002_ResolvePotOfGenerosity, 0, Ov002_CanActivatePotOfGenerosity, 0, 0 },
    { SHIEN_S_SPY, Ov002_ResolveChangeTargetControl, Ov002_FitsSlotShiensSpy,
      Ov002_CanActivateShiensSpy, 0, Ov002_ChooseFieldTarget },
    { FIRE_DARTS, Ov002_ResolveFireDarts, 0, Ov002_CanActivateWithEmptyHand, 0, 0 },
    { SPIRITUAL_EARTH_ART_KUROGANE, Ov002_ResolveReviveGraveTarget,
      Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivateSpiritualEarthArtKurogane,
      Ov002_StartSelectAndTributeMonster, Ov002_ChooseListTarget },
    { SPIRITUAL_WATER_ART_AOI, Ov002_ResolveSpiritualWaterArtAoi, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateWithCardsInOpposingHand, Ov002_StartSelectAndTributeMonster, 0 },
    { SPIRITUAL_FIRE_ART_KURENAI, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeByStats, 0,
      Ov002_StartSelectAndTributeMonster, 0 },
    { SPIRITUAL_WIND_ART_MIYABI, Ov002_ResolveSpiritualWindArtMiyabi,
      Ov002_FitsSlotOpposingCardTarget, Ov002_CanActivateSpiritualWindArtMiyabi,
      Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { A_RIVAL_APPEARS, Ov002_ResolveARivalAppears, Ov002_FitsSlotOpposingTargetByLevelOrCounter,
      Ov002_CanActivateSpecialSummonWithFreeZone, 0, Ov002_ChooseFieldTarget },
    { MAGICAL_EXPLOSION, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateMagicalExplosion, 0,
      0 },
    { RISING_ENERGY, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotFaceUpMonsterTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { D_D_TRAP_HOLE, Ov002_ResolveDDTrapHole, Ov002_FitsSlotDDTrapHole,
      Ov002_CanActivateDDTrapHole, 0, Ov002_ChooseDDTrapHole },
    { CONSCRIPTION, Ov002_ResolveConscription, 0, Ov002_CanActivateConscription, 0, 0 },
    { DIMENSION_WALL, Ov002_ResolveApplyKindFourPlayerEffect, 0, Ov002_CanActivateOnOpposingAttack,
      0, 0 },
    { PREPARE_TO_STRIKE_BACK, Ov002_ResolvePrepareToStrikeBack, 0, 0, 0, 0 },
    { TRIAGE, Ov002_ResolveNegateAndDestroySummon, 0, Ov002_CanActivateTriage,
      Ov002_StartPayLifePoints, 0 },
    { 0x1935, Ov002_ResolveCopyGraveEffectAndRemove, 0, Ov002_CanActivateGraveRemovalAtLowLife,
      Ov002_StartPayLifePoints, Ov002_ChooseListCopyThenEffectTargets },
    { DIVINE_SWORD_PHOENIX_BLADE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { LEVEL_MODULATION, Ov002_ResolveLevelModulation, 0, Ov002_CanActivateLevelModulation, 0,
      Ov002_ChooseListTarget },
    { OJAMUSCLE, Ov002_ResolveOjamuscle, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateOjamuscle, 0, Ov002_ChooseFieldTarget },
    { OJAMAGIC, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { CHTHONIAN_ALLIANCE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { FEATHER_SHOT, Ov002_ResolveFeatherShot, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateInMainPhaseOne, 0, Ov002_ChooseFieldTarget },
    { BONDING_H2O, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateBondingH2O, Ov002_StartChooseTwoOrThreeTributes, 0 },
    { CHTHONIAN_POLYMER, Ov002_ResolveChthonianPolymer, 0, Ov002_CanActivateChthonianPolymer,
      Ov002_StartChooseOneTribute, 0 },
    { CHTHONIAN_BLAST, Ov002_ResolveChthonianBlast, Ov002_FitsSlotFaceUpMonsterByStoredAttack,
      Ov002_CanActivateChthonianBlast, 0, 0 },
    { HERO_BARRIER, Ov002_ResolveHeroBarrier, 0, Ov002_CanActivateDuringEnemyTurnThroughBattle, 0,
      0 },
    { FEATHER_WIND, Ov002_ResolveNegateAndDestroyEffect, 0, Ov002_CanActivateSpellTrapResponse, 0,
      0 },
    { POT_OF_AVARICE, Ov002_ResolvePotOfAvarice, 0, Ov002_CanActivateWithFiveMonstersInGrave, 0,
      Ov002_ChooseMultipleListTargets },
    { DARK_WORLD_LIGHTNING, Ov002_ResolveDarkWorldLightning, Ov002_FitsSlotDestroyOtherSetCard,
      Ov002_CanActivateWithOtherHandCard, 0, Ov002_ChooseFieldTarget },
    { 0x1972, 0, 0, Ov002_CanActivatePlayOrSummonWithSlotMark, 0, 0 },
    { 0x1973, Ov002_ResolveReviveUnlessPlayerHasSummonMark, 0,
      Ov002_CanActivateListSummonWithFlag16Clear, Ov002_StartAddPlayerEffectForCopy,
      Ov002_ChooseListTarget },
    { 0x1974, Ov002_ResolveRecoverGraveTargets, 0, Ov002_CanActivateWithTwoListableCards, 0,
      Ov002_ChooseMultipleListTargets },
    { DARK_DEAL, Ov002_ResolveChangeAnsweredEffect, 0, Ov002_CanActivateDarkDeal,
      Ov002_StartPayLifePoints, 0 },
    { SIMULTANEOUS_LOSS, Ov002_ResolveSimultaneousLoss, 0, Ov002_CanActivateWithBothDecksNonempty,
      0, 0 },
    { WEED_OUT, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotFaceUpMonsterForMassDestruction, 0,
      Ov002_StartPayLifePoints, 0 },
    { THE_LEAGUE_OF_UNIFORM_NOMENCLATURE, Ov002_ResolveSummonMatchingDeckCopies,
      Ov002_FitsSlotOwnFaceUpTargetByTypeOrId, Ov002_CanActivateSummonWithNonemptyDeck, 0,
      Ov002_ChooseFieldTarget },
    { ROLL_OUT, Ov002_ResolveRollOut, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateEquipFromList, 0, Ov002_ChooseListTarget },
    { ARMED_CHANGER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget,
      Ov002_CanActivateWithListableOtherHandCard, Ov002_StartChooseAndSendHandCard,
      Ov002_ChooseEquipTarget },
    { HERO_RING, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { MAGICAL_BLAST, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateLifePointChange, 0, 0 },
    { BURST_RETURN, Ov002_ResolveReturnFittingSlotsToHand, Ov002_FitsSlotFaceUpGroupEffect,
      Ov002_CanActivateWithRequiredFaceUpAlly, 0, 0 },
    { BUBBLE_BLASTER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { BUBBLE_ILLUSION, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateWithRequiredFaceUpAlly,
      0, 0 },
    { CLAY_CHARGE, Ov002_ResolveClayCharge, 0, Ov002_CanActivateClayCharge, 0,
      Ov002_RevealFaceDownDefender },
    { MAGICAL_MALLET, Ov002_ResolveMagicalMallet, 0, Ov002_CanActivateWithOtherHandCard, 0, 0 },
    { INFERNO_RECKLESS_SUMMON, Ov002_ResolveInfernoRecklessSummon, 0,
      Ov002_CanActivateInfernoRecklessSummon, 0, Ov002_ChooseInfernoRecklessSummon },
    { RING_OF_DEFENSE, Ov002_ResolveChangeAnsweredEffect, 0, Ov002_CanActivateRingOfDefense, 0, 0 },
    { THE_GRAVE_OF_ENKINDLING, Ov002_ResolveReviveForBothPlayers, 0,
      Ov002_CanActivateTheGraveOfEnkindling, 0, Ov002_ChooseGraveTargetsForBothPlayers },
    { MISTOBODY, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { HERO_HEART, Ov002_ResolveCalculateTargetStatEffect, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateInMainPhaseOne, 0, Ov002_ChooseFieldTarget },
    { MAGNET_CIRCLE_LV2, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateSummonFromHandList, 0, 0 },
    { ANCIENT_GEAR_FACTORY, Ov002_ResolveAncientGearFactory, 0,
      Ov002_CanActivateAncientGearFactory, 0, 0 },
    { ANCIENT_GEAR_DRILL, Ov002_ResolveSetSpellFromDeck, 0, Ov002_CanActivateAncientGearDrill,
      Ov002_StartDiscardCost, 0 },
    { PHANTASMAL_MARTYRS, Ov002_ResolveSummonTokens, 0, Ov002_CanActivatePhantasmalMartyrs,
      Ov002_StartPhantasmalMartyrs, 0 },
    { CYCLONE_BOOMERANG, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { PHOTON_GENERATOR_UNIT, Ov002_ResolveSummonNamedListChoice,
      Ov002_FitsSlotTributeForSpecialSummon, Ov002_CanActivatePhotonGeneratorUnit,
      Ov002_StartChooseTwoOrThreeTributes, 0 },
    { 0x19b4, Ov002_ResolveCalculateTargetStatEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateWithCard19A7InGrave, 0, Ov002_ChooseFieldTarget },
    { 0x19b5, Ov002_ResolveSummonNamedListChoice, Ov002_FitsSlotTributeForSpecialSummon,
      Ov002_CanActivateSummonFromDeckOrList, Ov002_StartSelectAndTributeMonster, 0 },
    { DAMAGE_CONDENSER, Ov002_ResolveSummonDeckChoiceByPosition, 0,
      Ov002_CanActivateDamageCondenser, Ov002_StartDiscardCost, 0 },
    { TREASURE_MAP, Ov002_ResolveDrawThenDiscard, 0, Ov002_CanActivateTreasureMap, 0, 0 },
    { HERO_SPIRIT, Ov002_ResolveApplyPlayerEffect, 0, Ov002_CanActivateHeroSpirit, 0, 0 },
    { SYMBOL_OF_HERITAGE, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, 0, Ov002_ChooseListTarget },
    { 0x19d8, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseEquipTarget },
    { END_OF_THE_WORLD, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { KARMA_CUT, Ov002_ResolveKarmaCut, Ov002_FitsSlotOpposingFaceUpMonsterTarget,
      Ov002_CanActivateWithDiscardCost, Ov002_StartDiscardCost, Ov002_ChooseFieldTarget },
    { NEXT_TO_BE_LOST, Ov002_ResolveNextToBeLost, Ov002_FitsSlotOwnFaceUpTargetByCardRule,
      Ov002_CanActivateWithCardsInOwnDeck, 0, Ov002_ChooseFieldTarget },
    { GENERATION_SHIFT, Ov002_ResolveGenerationShift, Ov002_FitsSlotOwnFaceUpMonsterTarget,
      Ov002_CanActivateWithCardsInOwnDeck, 0, Ov002_ChooseFieldTarget },
    { FULL_SALVO, Ov002_ResolveFullSalvo, 0, Ov002_CanActivateWithOtherHandCard, 0, 0 },
    { SUCCESS_PROBABILITY_0, Ov002_ResolveSuccessProbability0, 0,
      Ov002_CanActivateSuccessProbability0, 0, 0 },
    { OPTION_HUNTER, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateOptionHunter, 0, 0 },
    { GOBLIN_OUT_OF_THE_FRYING_PAN, Ov002_ResolveGoblinOutOfTheFryingPan, 0,
      Ov002_CanActivateSpellTrapResponse, Ov002_StartPayLifePoints, 0 },
    { MALFUNCTION, Ov002_ResolveMalfunction, 0, Ov002_CanActivateSpellTrapResponse,
      Ov002_StartPayLifePoints, 0 },
    { THE_FLUTE_OF_SUMMONING_KURIBOH, Ov002_ResolveSummonOrAddDeckChoice, 0,
      Ov002_CanActivateWithCardsInOwnDeck, 0, 0 },
    { CANYON, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { GUARD_PENALTY, Ov002_ResolveApplyTurnTargetEffect, Ov002_FitsSlotMonsterTarget, 0, 0,
      Ov002_ChooseFieldTarget },
    { CLOCK_TOWER_PRISON, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { MISFORTUNE, Ov002_ResolveMisfortune, Ov002_FitsSlotTargetableOpposingFaceUp,
      Ov002_CanActivateMisfortune, 0, Ov002_ChooseFieldTarget },
    { GRAND_CONVERGENCE, Ov002_ResolveGrandConvergence, 0, Ov002_CanActivateGrandConvergence, 0,
      0 },
    { H_HEATED_HEART, Ov002_ResolveApplyKindTwoToTarget, Ov002_FitsSlotOwnFaceUpMonsterTarget, 0,
      0, Ov002_ChooseFieldTarget },
    { E_EMERGENCY_CALL, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateWithCardsInOwnDeck,
      0, 0 },
    { R_RIGHTEOUS_JUSTICE, Ov002_ResolveDestroyCountedTargets, Ov002_FitsSlotOtherSpellTrap,
      Ov002_CanActivateRRighteousJustice, 0, 0 },
    { O_OVERSOUL, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateSpecialSummonFromList, 0,
      Ov002_ChooseListTarget },
    { HERO_FLASH, Ov002_ResolveHEROFlash, 0, Ov002_CanActivateHEROFlash, Ov002_StartHEROFlash, 0 },
    { ELEMENTAL_RECHARGE, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateLifePointChange, 0,
      0 },
    { DESTRUCTION_OF_DESTINY, Ov002_ResolveDestructionOfDestiny, 0,
      Ov002_CanActivateDestructionOfDestiny, 0, 0 },
    { D_TIME, Ov002_ResolveAddDeckChoiceToHand, 0, Ov002_CanActivateDTime, 0, 0 },
    { DESTINY_SIGNAL, Ov002_ResolveSummonNamedListChoice, 0,
      Ov002_CanActivateSummonAfterOwnBattleLoss, 0, 0 },
    { D_SHIELD, Ov002_ResolveDShield, 0, Ov002_CanActivateDShield, 0,
      Ov002_ChooseStoreDefenderCopy },
    { ELEMENTAL_ABSORBER, Ov002_ResolveElementalAbsorber, 0, Ov002_CanActivateWithMonsterInHand, 0,
      0 },
    { MACRO_COSMOS, Ov002_ResolveMacroCosmos, 0, Ov002_CanActivateMacroCosmos,
      Ov002_StartOfferEffectAndApplyCost, 0 },
    { CELESTIAL_TRANSFORMATION, Ov002_ResolveSpecialSummonFromHand, 0,
      Ov002_CanActivateSummonFromHandList, 0, 0 },
    { 0x1a32, Ov002_ResolveMarkTargetDestroyOrSummon, Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0,
      0, Ov002_ChooseFieldTarget },
    { LIFE_EQUALIZER, Ov002_ResolveLifeEqualizer, 0, Ov002_CanActivateLifeEqualizer, 0, 0 },
    { ICARUS_ATTACK, Ov002_ResolveDestroySelectedSlots, Ov002_FitsSlotTributeOrFollowUpTarget, 0,
      Ov002_StartSelectAndTributeMonster, Ov002_ChooseDistinctFieldTargets },
    { MIRACULOUS_DESCENT, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSpecialSummonFromList, 0, Ov002_ChooseListTarget },
    { FORCED_BACK, Ov002_ResolveForcedBack, 0, Ov002_CanActivateForcedBack, 0, 0 },
    { HYSTERIC_PARTY, Ov002_ResolveHystericParty, 0, Ov002_CanActivateSummonFromListWithDiscard,
      Ov002_StartDiscardCost, 0 },
    { SUPERCHARGE, Ov002_ResolveDrawCards, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateSupercharge, 0, 0 },
    { VEHICROID_CONNECTION_ZONE, Ov002_ResolveFusionSummon, 0, Ov002_CanActivateFusionFromList, 0,
      0 },
    { WONDER_GARAGE, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { DARK_CITY, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { MAUSOLEUM_OF_THE_EMPEROR, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { D_CHAIN, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0, Ov002_ChooseEquipTarget },
    { D_SPIRIT, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateDSpirit, 0, 0 },
    { DESTINY_MIRAGE, Ov002_ResolveDestinyMirage, 0, Ov002_CanActivateDestinyMirage, 0, 0 },
    { CONTACT, Ov002_ResolveContact, Ov002_FitsSlotOwnFaceUpMonsterByRule,
      Ov002_CanActivateSummonWithDeckOrList, 0, 0 },
    { NEO_SPACE, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { FAKE_HERO, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateSummonFromHandList, 0, 0 },
    { COMMON_SOUL, Ov002_ResolveCommonSoul, Ov002_FitsSlotFaceUpTargetByCardRule,
      Ov002_CanActivateSummonByHandEntry, 0, Ov002_ChooseFieldTarget },
    { SPELL_CALLING, 0, 0, Ov002_CanActivateNever, 0, 0 },
    { FUTURE_FUSION, Ov002_ResolveDelayedFusionFromDeck, 0, Ov002_CanActivateFutureFusion, 0, 0 },
    { OVERLOAD_FUSION, Ov002_ResolveFusionFromList, 0, Ov002_CanActivateFusionFromList, 0, 0 },
    { 0x1a98, Ov002_ResolveSummonFromDeckOrTake2000, Ov002_FitsSlotSendWithinLevelTwelve,
      Ov002_CanActivateSummonWithDeckOrList, Ov002_StartSendMonstersAndTotalLevels, 0 },
    { THE_PATHS_OF_DESTINY, Ov002_ResolveThePathsOfDestiny, 0, 0, 0, 0 },
    { 0x1a9a, Ov002_ResolveDestroyTarget, Ov002_FitsSlotSendMonsterOrDestroySpellTrap,
      Ov002_CanActivateSendMonsterAndHitSpellTrap, Ov002_StartSelectAndSendSlot,
      Ov002_ChooseFieldTarget },
    { FOSSIL_EXCAVATION, Ov002_ResolveSummonAndLinkTarget, 0,
      Ov002_CanActivateSummonFromListWithDiscard, Ov002_StartDiscardCost, Ov002_ChooseListTarget },
    { 0x1a9c, Ov002_ResolveLinkTargetToSource, Ov002_FitsSlotOpposingTargetByLevelOrCounter, 0, 0,
      Ov002_ChooseFieldTarget },
    { ROYAL_WRIT_OF_TAXATION, Ov002_ResolveRoyalWritOfTaxation, 0,
      Ov002_CanActivateRoyalWritOfTaxation, 0, 0 },
    { CYCLONE_BLADE, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { HUNTING_INSTINCT, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateHuntingInstinct, 0,
      0 },
    { SURVIVAL_INSTINCT, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateRemoveFromOwnGrave,
      Ov002_StartSurvivalInstinct, 0 },
    { BIG_EVOLUTION_PILL, 0, Ov002_FitsSlotTributeByStats, 0, Ov002_StartSelectAndTributeMonster,
      0 },
    { TAIL_SWIPE, Ov002_ResolveTailSwipe, Ov002_FitsSlotTailSwipe, 0, 0, Ov002_ChooseFieldTarget },
    { JURASSIC_WORLD, Ov002_ResolveReplaceFieldSpell, 0, 0, 0, 0 },
    { VOLCANIC_ERUPTION, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherAffectedCard,
      Ov002_CanActivateVolcanicEruption, 0, 0 },
    { SEISMIC_SHOCKWAVE, Ov002_ResolveBlockSelectedZones, 0, Ov002_CanActivateSeismicShockwave, 0,
      Ov002_ChooseSeismicShockwave },
    { ANCIENT_GEAR_TANK, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { ANCIENT_GEAR_EXPLOSIVE, Ov002_ResolveAncientGearExplosive,
      Ov002_FitsSlotOwnFaceUpTargetByCardRule, 0, 0, Ov002_ChooseFieldTarget },
    { ANCIENT_GEAR_FIST, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { 0x1aca, Ov002_ResolvePlaceTrapAsMonster, 0, Ov002_CanActivateEnemyMainPhaseTrapMonster, 0,
      0 },
    { 0x1af2, Ov002_ResolveAddTargetCounterByEffect, Ov002_FitsSlotOpposingFaceUpMonsterTarget, 0,
      0, Ov002_ChooseFieldTarget },
    { FLASH_OF_THE_FORBIDDEN_SPELL, Ov002_ResolveDestroyFittingSlots,
      Ov002_FitsSlotDestroyOpposingMonsters, Ov002_CanActivateFlashOfTheForbiddenSpell, 0, 0 },
    { RITUAL_FOREGONE, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateRitualForegone,
      Ov002_StartMarkUseAndPayLifePoints, 0 },
    { INSTANT_FUSION, Ov002_ResolveInstantFusion, 0, Ov002_CanActivateInstantFusion,
      Ov002_StartMarkUseAndPayLifePoints, 0 },
    { COUNTER_CLEANER, Ov002_ResolveCounterCleaner, Ov002_FitsSlotCounterCleaner, 0,
      Ov002_StartPayLifePoints, 0 },
    { LINEAR_ACCELERATOR_CANNON, Ov002_ResolveLifePointChanges, Ov002_FitsSlotTributeMonster,
      Ov002_CanActivateLinearAcceleratorCannon, Ov002_StartSelectAndTributeMonster, 0 },
    { CHAIN_STRIKE, Ov002_ResolveLifePointChanges, 0, Ov002_CanActivateWithDistinctChainIds, 0, 0 },
    { MIRACULOUS_REBIRTH, Ov002_ResolveReviveGraveTarget, 0, Ov002_CanActivateMiraculousRebirth, 0,
      Ov002_ChooseListTarget },
    { MYSTICAL_WIND_TYPHOON, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherSpellTrap,
      Ov002_CanActivateMysticalWindTyphoon, 0, Ov002_ChooseFieldTarget },
    { LEVEL_DOWN, Ov002_ResolveLevelDown, Ov002_FitsSlotFaceUpTargetByCardRule, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1afe, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotOtherCardInColumn,
      Ov002_CanActivateWithExactlyThreeFits, 0, 0 },
    { STRAIGHT_FLUSH, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotStraightFlush,
      Ov002_CanActivateStraightFlush, 0, 0 },
    { JUSTI_BREAK, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotJustiBreak,
      Ov002_CanActivateJustiBreak, 0, 0 },
    { CHAIN_HEALING, Ov002_ResolveChangeLifeAndRecycleByChain, 0, 0, 0, 0 },
    { CHAIN_DETONATION, Ov002_ResolveChangeLifeAndRecycleByChain, 0, 0, 0, 0 },
    { ACCUMULATED_FORTUNE, Ov002_ResolveDrawCards, 0, Ov002_CanActivateAccumulatedFortune, 0, 0 },
    { VANITY_S_CALL, Ov002_ResolveVanitysCall, 0, Ov002_CanActivateVanitysCall,
      Ov002_StartPayLifePoints, 0 },
    { BLACK_HORN_OF_HEAVEN, Ov002_ResolveNegateAndDestroySummon, 0,
      Ov002_CanActivateBlackHornOfHeaven, 0, 0 },
    { ANCIENT_GEAR_WORKSHOP, Ov002_ResolveRecoverGraveTargets, 0,
      Ov002_CanActivateWithListableCard, 0, Ov002_ChooseListTarget },
    { LIGHT_LASER, Ov002_ResolveEquipTarget, Ov002_FitsSlotEquipTarget, 0, 0,
      Ov002_ChooseEquipTarget },
    { BURIAL_FROM_A_DIFFERENT_DIMENSION, Ov002_ResolveReturnRemovedTargetsToGrave, 0,
      Ov002_CanActivateBurialFromADifferentDimension, 0, Ov002_ChooseMultipleListTargets },
    { EDGE_HAMMER, Ov002_ResolveEdgeHammer, Ov002_FitsSlotTributeOrFollowUpTarget, 0,
      Ov002_StartSelectAndTributeMonster, Ov002_ChooseFieldTarget },
    { 0x1b1f, Ov002_ResolveCancelAttackThenSearchDeck, Ov002_FitsSlotTributeByStats,
      Ov002_CanActivateEnemyAttackWithDeck, Ov002_StartSelectAndTributeMonster, 0 },
    { MERCILESS_CROSSOUT, Ov002_ResolveMercilessCrossout, Ov002_FitsSlotOwnMonsterTarget,
      Ov002_CanActivateWithCardsInOpposingHand, 0, Ov002_ChooseFieldTarget },
    { RETURN_SOUL, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0, Ov002_CanActivateReturnSoul, 0,
      Ov002_ChooseMultipleListTargets },
    { DAMAGE_POLYLIZER, Ov002_ResolveDamagePolylizer, 0, Ov002_CanActivateDamageReplyWithDeckCheck,
      0, 0 },
    { FUSION_GUARD, Ov002_ResolveFusionGuard, 0, Ov002_CanActivateDamageReplyWithDeckCheck, 0, 0 },
    { DESTINY_DRAW, Ov002_ResolveDrawCards, 0, Ov002_CanActivateDrawWithHandCost,
      Ov002_StartChooseAndDiscardHandCard, 0 },
    { OVER_DESTINY, Ov002_ResolveOverDestiny, 0, Ov002_CanActivateOverDestiny, 0,
      Ov002_ChooseListTarget },
    { D_COUNTER, Ov002_ResolveDestroyFittingSlots, Ov002_FitsSlotDCounter,
      Ov002_CanActivateDCounter, 0, 0 },
    { ETERNAL_DREAD, Ov002_ResolveEternalDread, Ov002_FitsSlotAddClockCounters, 0, 0, 0 },
    { 0x1b53, Ov002_ResolveSpecialSummonFromHand, 0, Ov002_CanActivateSummonFromHandList, 0, 0 },
    { 0x1b55, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x1b56, Ov002_ResolveRitualSummon, 0, Ov002_CanActivateRitualSummon, 0, 0 },
    { 0x1b57, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap, 0,
      Ov002_StartPayLifePoints, Ov002_ChooseFieldTarget },
    { 0x1b5a, Ov002_ResolveBothDrawThenDiscard, 0, Ov002_CanActivateWithBothDecksNonempty, 0, 0 },
    { 0x1b62, Ov002_ResolveShuffleGraveTargetsIntoDeck, 0, Ov002_CanActivateWithTwoListableCards,
      0, Ov002_ChooseMultipleListTargets },
    { 0x1b63, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTargetByRule, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1b64, Ov002_ResolveDestroyTarget, Ov002_FitsSlotDestroyFaceUpTargetByRule, 0, 0,
      Ov002_ChooseFieldTarget },
    { 0x1b65, Ov002_ResolveSummonAndLinkTarget, 0, Ov002_CanActivateSpecialSummonFromList, 0,
      Ov002_ChooseListTarget },
};
