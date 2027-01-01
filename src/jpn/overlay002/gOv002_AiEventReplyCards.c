/* gOv002_AiEventReplyCards: the computer's tests before it answers with a card in a chain
 * (Ov002_AiChooseEventReply). */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai_event.h"

extern CardFunction Ov002_AiRepliesWithMaskOfRestrict;
extern CardFunction Ov002_AiRepliesWithSangaKazejinSuijin;
extern CardFunction Ov002_AiRepliesWithInjectionFairyLily;
extern CardFunction Ov002_AiRepliesWithKuriboh;
extern CardFunction Ov002_AiRepliesWithCollectedPower;
extern CardFunction Ov002_AiRepliesWithTimeMachine;
extern CardFunction Ov002_AiRepliesWithRopeOfLife;
extern CardFunction Ov002_AiRepliesWithSkillDrain;
extern CardFunction Ov002_AiRepliesWithSpiritualFireArtKurenai;
extern CardFunction Ov002_AiRepliesWithEdgeHammer;
extern CardFunction Ov002_AiRepliesWithIcarusAttack;
extern CardFunction Ov002_AiRepliesWithMagicalDimension;
extern CardFunction Ov002_AiRepliesWithEarthshaker;
extern CardFunction Ov002_AiRepliesWithSebeksBlessing;
extern CardFunction Ov002_AiRepliesWithTheRegulationOfTribe;
extern CardFunction Ov002_AiRepliesWithBlindDestruction;
extern CardFunction Ov002_AiRepliesWithGraverobbersRetribution;
extern CardFunction Ov002_AiRepliesWithMysticalSpaceTyphoon;
extern CardFunction Ov002_AiHasNewOpposingSetAtEnd;
extern CardFunction Ov002_AiRepliesWithRingOfDestruction;
extern CardFunction Ov002_AiRepliesWithBattleScarred;
extern CardFunction Ov002_AiRepliesWithDestructionRing;
extern CardFunction Ov002_AiRepliesWithJustDesserts;
extern CardFunction Ov002_AiRepliesWithGiftOfTheMysticalElf;
extern CardFunction Ov002_AiRepliesWithTheEyeOfTruth;
extern CardFunction Ov002_AiShouldRevealSetMonsters;
extern CardFunction Ov002_AiRepliesWithAquaChorus;
extern CardFunction Ov002_AiRepliesWithChainDestruction;
extern CardFunction Ov002_AiShouldClearOnSummon;
extern CardFunction Ov002_AiRepliesWithTwoProngedAttack;
extern CardFunction Ov002_AiRepliesWithUltimateOffering;
extern CardFunction Ov002_AiRepliesWithCurseOfFiend;
extern CardFunction Ov002_AiRepliesWithSolomonsLawbook;
extern CardFunction Ov002_AiRepliesWithSkullLair;
extern CardFunction Ov002_AiRepliesWithTimeSeal;
extern CardFunction Ov002_AiRepliesWithExchangeOfTheSpirit;
extern CardFunction Ov002_AiRepliesWithFiendComedian;
extern CardFunction Ov002_AiShouldResetFlipMonster;
extern CardFunction Ov002_AiRepliesWithBurstBreath;
extern CardFunction Ov002_AiShouldDiscardForRemoval;
extern CardFunction Ov002_AiRepliesWithKarmaCut;
extern CardFunction Ov002_AiRepliesWithThunderOfRuler;
extern CardFunction Ov002_AiHasEventCardAttackAtLeast1200;
extern CardFunction Ov002_AiRepliesWithNonAggressionArea;
extern CardFunction Ov002_AiRepliesWithAHeroEmerges;
extern CardFunction Ov002_AiRepliesWithTaunt;
extern CardFunction Ov002_AiDealsThousandOrLethal;
extern CardFunction Ov002_AiCanDiscardToHitMoreOpposingSlots;
extern CardFunction Ov002_AiRepliesWithGrandConvergence;
extern CardFunction Ov002_AiRepliesWithXingZhenHu;
extern CardFunction Ov002_AiRepliesWithDisturbanceStrategy;
extern CardFunction Ov002_AiRepliesWithEternalDread;
extern CardFunction Ov002_AiRepliesWithFossilExcavation;
extern CardFunction Ov002_AiRepliesWithVolcanicEruption;
extern CardFunction Ov002_AiRepliesWithOrderToSmash;
extern CardFunction Ov002_AiRepliesWithBubbleIllusion;
extern CardFunction Ov002_AiRepliesWithSuperRejuvenation;
extern CardFunction Ov002_AiHasLinkToReplyTo;
extern CardFunction Ov002_AiRepliesWithAssaultOnGHQ;
extern CardFunction Ov002_AiHasMonsterWithListChoices;
extern CardFunction Ov002_AiIsOpposingDirectAttackOrEnd;
extern CardFunction Ov002_AiRepliesWithAFeintPlan;
extern CardFunction Ov002_AiRepliesWithThreateningRoar;
extern CardFunction Ov002_AiRepliesWithChthonianBlast;
extern CardFunction Ov002_AiRepliesWithOptionHunter;
extern CardFunction Ov002_AiRepliesWithInfernoRecklessSummon;
extern CardFunction Ov002_AiRepliesWithArmoredGlass;
extern CardFunction Ov002_AiRepliesWithDDTrapHole;
extern CardFunction Ov002_AiRepliesWithExarionUniverse;
extern CardFunction Ov002_AiRepliesWithBottomlessShiftingSand;
extern CardFunction Ov002_AiRepliesWithZeroGravity;

const CardFunctionEntry gOv002_AiEventReplyCards[202] = {
    { SANGA_OF_THE_THUNDER, Ov002_AiRepliesWithSangaKazejinSuijin },
    { KAZEJIN, Ov002_AiRepliesWithSangaKazejinSuijin },
    { SUIJIN, Ov002_AiRepliesWithSangaKazejinSuijin },
    { INJECTION_FAIRY_LILY, Ov002_AiRepliesWithInjectionFairyLily },
    { KURIBOH, Ov002_AiRepliesWithKuriboh },
    { SUPERCHARGE, Ov002_AiAlwaysAcceptCard },
    { WINGED_KURIBOH_LV10, Ov002_AiAlwaysAcceptCard },
    { PINEAPPLE_BLAST, Ov002_AiAlwaysAcceptCard },
    { HOUSE_OF_ADHESIVE_TAPE, Ov002_AiAlwaysAcceptCard },
    { EATGABOON, Ov002_AiAlwaysAcceptCard },
    { TRAP_HOLE, Ov002_AiAlwaysAcceptCard },
    { TRAGEDY, Ov002_AiAlwaysAcceptCard },
    { 0x168f, Ov002_AiAlwaysAcceptCard },
    { ADHESION_TRAP_HOLE, Ov002_AiHasEventCardAttackAtLeast1200 },
    { 0x15c6, Ov002_AiHasEventCardAttackAtLeast1200 },
    { NUMINOUS_HEALER, Ov002_AiAlwaysAcceptCard },
    { ATTACK_AND_RECEIVE, Ov002_AiAlwaysAcceptCard },
    { APPROPRIATE, Ov002_AiAlwaysAcceptCard },
    { FORCED_REQUISITION, Ov002_AiAlwaysAcceptCard },
    { SHADOW_OF_EYES, Ov002_AiAlwaysAcceptCard },
    { ROPE_OF_SPIRIT, Ov002_AiAlwaysAcceptCard },
    { 0x14d7, Ov002_AiAlwaysAcceptCard },
    { CHTHONIAN_POLYMER, Ov002_AiAlwaysAcceptCard },
    { HIDDEN_SOLDIERS, Ov002_AiAlwaysAcceptCard },
    { DESTRUCTION_PUNCH, Ov002_AiAlwaysAcceptCard },
    { CROSS_COUNTER, Ov002_AiAlwaysAcceptCard },
    { CLAY_CHARGE, Ov002_AiAlwaysAcceptCard },
    { NUTRIENT_Z, Ov002_AiAlwaysAcceptCard },
    { DROP_OFF, Ov002_AiAlwaysAcceptCard },
    { SEISMIC_SHOCKWAVE, Ov002_AiAlwaysAcceptCard },
    { FRUITS_OF_KOZAKYS_STUDIES, Ov002_AiAlwaysAcceptCard },
    { FRUITS_OF_KOZAKYS_STUDIES, Ov002_AiAlwaysAcceptCard },
    { FORCED_BACK, Ov002_AiHasNoOwnSummonEvent },
    { ROYAL_OPPRESSION, Ov002_AiHasNoOwnSummonEvent },
    { TRIAGE, Ov002_AiHasNoOwnSummonEvent },
    { HORN_OF_HEAVEN, Ov002_AiHasNoOwnSummonEvent },
    { SOLEMN_JUDGMENT, Ov002_AiRepliesWithSolemnJudgment },
    { GUST, Ov002_AiHasFittingOpposingSlot },
    { DRIVING_SNOW, Ov002_AiHasFittingOpposingSlot },
    { ARMORED_GLASS, Ov002_AiRepliesWithArmoredGlass },
    { MICHIZURE, Ov002_AiHasFittingOpposingSlot },
    { MISPOLYMERIZATION, Ov002_AiHasNoFittingOwnSlot },
    { ROPE_OF_LIFE, Ov002_AiRepliesWithRopeOfLife },
    { TIME_MACHINE, Ov002_AiRepliesWithTimeMachine },
    { SEBEK_S_BLESSING, Ov002_AiRepliesWithSebeksBlessing },
    { CHAIN_DESTRUCTION, Ov002_AiRepliesWithChainDestruction },
    { CHAIN_DISAPPEARANCE, Ov002_AiHasNoOwnSummonEvent },
    { BOTTOMLESS_TRAP_HOLE, Ov002_AiHasNoOwnSummonEvent },
    { D_D_TRAP_HOLE, Ov002_AiRepliesWithDDTrapHole },
    { TORRENTIAL_TRIBUTE, Ov002_AiShouldClearOnSummon },
    { NEEDLE_CEILING, Ov002_AiShouldClearOnSummon },
    { NON_AGGRESSION_AREA, Ov002_AiRepliesWithNonAggressionArea },
    { MYSTICAL_SPACE_TYPHOON, Ov002_AiRepliesWithMysticalSpaceTyphoon },
    { DUST_TORNADO, Ov002_AiHasNewOpposingSetAtEnd },
    { TOKEN_FEASTEVIL, Ov002_AiHasFittingOpposingSlot },
    { TOKEN_THANKSGIVING, Ov002_AiHasFittingOpposingSlot },
    { THUNDER_OF_RULER, Ov002_AiRepliesWithThunderOfRuler },
    { ULTIMATE_OFFERING, Ov002_AiRepliesWithUltimateOffering },
    { CURSE_OF_FIEND, Ov002_AiRepliesWithCurseOfFiend },
    { SOLOMON_S_LAWBOOK, Ov002_AiRepliesWithSolomonsLawbook },
    { TAUNT, Ov002_AiRepliesWithTaunt },
    { 0x1973, Ov002_AiIsOpposingDirectAttackOrEnd },
    { 0x172f, Ov002_AiIsOpposingDirectAttackOrEnd },
    { A_HERO_EMERGES, Ov002_AiRepliesWithAHeroEmerges },
    { HERO_SIGNAL, Ov002_AiHasListableCards },
    { DESTINY_SIGNAL, Ov002_AiHasListableCards },
    { DAMAGE_CONDENSER, Ov002_AiHasListableCards },
    { THE_GRAVE_OF_ENKINDLING, Ov002_AiHasListableCards },
    { DESTINY_MIRAGE, Ov002_AiHasListableCards },
    { INFERNO_RECKLESS_SUMMON, Ov002_AiRepliesWithInfernoRecklessSummon },
    { A_FEINT_PLAN, Ov002_AiRepliesWithAFeintPlan },
    { THREATENING_ROAR, Ov002_AiRepliesWithThreateningRoar },
    { OPTION_HUNTER, Ov002_AiRepliesWithOptionHunter },
    { CHTHONIAN_BLAST, Ov002_AiRepliesWithChthonianBlast },
    { DESTINY_BOARD, Ov002_AiIsOpponentsEndPhase },
    { THE_FIRST_SARCOPHAGUS, Ov002_AiIsOpponentsEndPhase },
    { BOTTOMLESS_SHIFTING_SAND, Ov002_AiRepliesWithBottomlessShiftingSand },
    { CHAIN_BURST, Ov002_AiIsOpponentsEndPhase },
    { EXARION_UNIVERSE, Ov002_AiRepliesWithExarionUniverse },
    { READY_FOR_INTERCEPTING, Ov002_AiShouldResetFlipMonster },
    { BOOK_OF_MOON, Ov002_AiShouldResetFlipMonster },
    { EXCHANGE_OF_THE_SPIRIT, Ov002_AiRepliesWithExchangeOfTheSpirit },
    { PENALTY_GAME, Ov002_AiAlwaysAcceptCard },
    { EMBODIMENT_OF_APOPHIS, Ov002_AiAlwaysAcceptCard },
    { STRONGHOLD_THE_MOVING_FORTRESS, Ov002_AiAlwaysAcceptCard },
    { ROBBIN_GOBLIN, Ov002_AiAlwaysAcceptCard },
    { ROBBIN_ZOMBIE, Ov002_AiAlwaysAcceptCard },
    { BACKUP_SOLDIER, Ov002_AiAlwaysAcceptCard },
    { LIGHT_OF_INTERVENTION, Ov002_AiAlwaysAcceptCard },
    { GAMBLE, Ov002_AiAlwaysAcceptCard },
    { TORNADO_WALL, Ov002_AiAlwaysAcceptCard },
    { SOLEMN_WISHES, Ov002_AiAlwaysAcceptCard },
    { RESPECT_PLAY, Ov002_AiAlwaysAcceptCard },
    { SKULL_INVITATION, Ov002_AiAlwaysAcceptCard },
    { CRUSH_CARD_VIRUS, Ov002_AiAlwaysAcceptCard },
    { DECK_DEVASTATION_VIRUS, Ov002_AiAlwaysAcceptCard },
    { MAGICAL_THORN, Ov002_AiAlwaysAcceptCard },
    { MINOR_GOBLIN_OFFICIAL, Ov002_AiAlwaysAcceptCard },
    { LIGHTFORCE_SWORD, Ov002_AiAlwaysAcceptCard },
    { DNA_SURGERY, Ov002_AiAlwaysAcceptCard },
    { DNA_TRANSPLANT, Ov002_AiAlwaysAcceptCard },
    { NEEDLE_WALL, Ov002_AiAlwaysAcceptCard },
    { VENGEFUL_BOG_SPIRIT, Ov002_AiAlwaysAcceptCard },
    { HUMAN_WAVE_TACTICS, Ov002_AiAlwaysAcceptCard },
    { LABYRINTH_OF_NIGHTMARE, Ov002_AiAlwaysAcceptCard },
    { BAD_REACTION_TO_SIMOCHI, Ov002_AiAlwaysAcceptCard },
    { SELF_DESTRUCT_BUTTON, Ov002_AiAlwaysAcceptCard },
    { HIDDEN_BOOK_OF_SPELL, Ov002_AiAlwaysAcceptCard },
    { MIND_WIPE, Ov002_AiAlwaysAcceptCard },
    { FROZEN_SOUL, Ov002_AiAlwaysAcceptCard },
    { BACKFIRE, Ov002_AiAlwaysAcceptCard },
    { 0x17bf, Ov002_AiAlwaysAcceptCard },
    { 0x1974, Ov002_AiAlwaysAcceptCard },
    { LIFE_ABSORBING_MACHINE, Ov002_AiAlwaysAcceptCard },
    { INFERNO_TEMPEST, Ov002_AiAlwaysAcceptCard },
    { A_RIVAL_APPEARS, Ov002_AiAlwaysAcceptCard },
    { SPATIAL_COLLAPSE, Ov002_AiAlwaysAcceptCard },
    { RAY_OF_HOPE, Ov002_AiAlwaysAcceptCard },
    { TOWER_OF_BABEL, Ov002_AiAlwaysAcceptCard },
    { ANTI_SPELL_FRAGRANCE, Ov002_AiAlwaysAcceptCard },
    { FATAL_ABACUS, Ov002_AiAlwaysAcceptCard },
    { MIRACLE_RESTORING, Ov002_AiAlwaysAcceptCard },
    { ARSENAL_ROBBER, Ov002_AiAlwaysAcceptCard },
    { BLASTING_THE_RUINS, Ov002_AiAlwaysAcceptCard },
    { HEAVY_SLUMP, Ov002_AiAlwaysAcceptCard },
    { SIMULTANEOUS_LOSS, Ov002_AiAlwaysAcceptCard },
    { FIRE_DARTS, Ov002_AiAlwaysAcceptCard },
    { MAGICAL_EXPLOSION, Ov002_AiAlwaysAcceptCard },
    { PIKERU_S_SECOND_SIGHT, Ov002_AiAlwaysAcceptCard },
    { ENERVATING_MIST, Ov002_AiAlwaysAcceptCard },
    { FINAL_ATTACK_ORDERS, Ov002_AiAlwaysAcceptCard },
    { RITE_OF_SPIRIT, Ov002_AiAlwaysAcceptCard },
    { TRAP_DUSTSHOOT, Ov002_AiAlwaysAcceptCard },
    { FUH_RIN_KA_ZAN, Ov002_AiAlwaysAcceptCard },
    { 0x1a37, Ov002_AiAlwaysAcceptCard },
    { CYBER_SUMMON_BLASTER, Ov002_AiAlwaysAcceptCard },
    { 0x1765, Ov002_AiAlwaysAcceptCard },
    { MACRO_COSMOS, Ov002_AiAlwaysAcceptCard },
    { 0x1a9c, Ov002_AiAlwaysAcceptCard },
    { THE_PATHS_OF_DESTINY, Ov002_AiAlwaysAcceptCard },
    { SUCCESS_PROBABILITY_0, Ov002_AiAlwaysAcceptCard },
    { HUNTING_INSTINCT, Ov002_AiAlwaysAcceptCard },
    { CURSE_OF_DARKNESS, Ov002_AiAlwaysAcceptCard },
    { OMINOUS_FORTUNETELLING, Ov002_AiIsOpponentsEndPhase },
    { ZERO_GRAVITY, Ov002_AiRepliesWithZeroGravity },
    { ROCK_BOMBARDMENT, Ov002_AiHasListableCards },
    { 0x165a, Ov002_AiHasListableCards },
    { MAGICIANS_CIRCLE, Ov002_AiHasListableCards },
    { ROLL_OUT, Ov002_AiHasListableCards },
    { ACID_TRAP_HOLE, Ov002_AiHasFittingOpposingSlot },
    { REALLY_ETERNAL_REST, Ov002_AiHasNoFittingOwnSlot },
    { DISARMAMENT, Ov002_AiHasNoFittingOwnSlot },
    { WEED_OUT, Ov002_AiHasNoFittingOwnSlot },
    { ICARUS_ATTACK, Ov002_AiRepliesWithIcarusAttack },
    { MAGICAL_DIMENSION, Ov002_AiRepliesWithMagicalDimension },
    { FIEND_COMEDIAN, Ov002_AiRepliesWithFiendComedian },
    { SKILL_DRAIN, Ov002_AiRepliesWithSkillDrain },
    { SPIRITUAL_FIRE_ART_KURENAI, Ov002_AiRepliesWithSpiritualFireArtKurenai },
    { EDGE_HAMMER, Ov002_AiRepliesWithEdgeHammer },
    { TIME_SEAL, Ov002_AiRepliesWithTimeSeal },
    { BATTLE_SCARRED, Ov002_AiRepliesWithBattleScarred },
    { MASK_OF_RESTRICT, Ov002_AiRepliesWithMaskOfRestrict },
    { COLLECTED_POWER, Ov002_AiRepliesWithCollectedPower },
    { EARTHSHAKER, Ov002_AiRepliesWithEarthshaker },
    { THE_REGULATION_OF_TRIBE, Ov002_AiRepliesWithTheRegulationOfTribe },
    { BLIND_DESTRUCTION, Ov002_AiRepliesWithBlindDestruction },
    { GRAVEROBBER_S_RETRIBUTION, Ov002_AiRepliesWithGraverobbersRetribution },
    { RING_OF_DESTRUCTION, Ov002_AiRepliesWithRingOfDestruction },
    { DESTRUCTION_RING, Ov002_AiRepliesWithDestructionRing },
    { JUST_DESSERTS, Ov002_AiRepliesWithJustDesserts },
    { GIFT_OF_THE_MYSTICAL_ELF, Ov002_AiRepliesWithGiftOfTheMysticalElf },
    { CEMETARY_BOMB, Ov002_AiDealsThousandOrLethal },
    { SECRET_BARREL, Ov002_AiDealsThousandOrLethal },
    { SOLAR_RAY, Ov002_AiDealsThousandOrLethal },
    { CEASEFIRE, Ov002_AiShouldRevealSetMonsters },
    { THE_SPELL_ABSORBING_LIFE, Ov002_AiShouldRevealSetMonsters },
    { AQUA_CHORUS, Ov002_AiRepliesWithAquaChorus },
    { TWO_PRONGED_ATTACK, Ov002_AiRepliesWithTwoProngedAttack },
    { SKULL_LAIR, Ov002_AiRepliesWithSkullLair },
    { THE_EYE_OF_TRUTH, Ov002_AiRepliesWithTheEyeOfTruth },
    { RAIGEKI_BREAK, Ov002_AiShouldDiscardForRemoval },
    { BURST_BREATH, Ov002_AiRepliesWithBurstBreath },
    { PHOENIX_WING_WIND_BLAST, Ov002_AiShouldDiscardForRemoval },
    { KARMA_CUT, Ov002_AiRepliesWithKarmaCut },
    { ASSAULT_ON_GHQ, Ov002_AiRepliesWithAssaultOnGHQ },
    { THE_LEAGUE_OF_UNIFORM_NOMENCLATURE, Ov002_AiHasMonsterWithListChoices },
    { NEXT_TO_BE_LOST, Ov002_AiHasMonsterWithListChoices },
    { MIND_HAXORZ, Ov002_AiHasNewOpposingSetAtEnd },
    { GRAND_CONVERGENCE, Ov002_AiRepliesWithGrandConvergence },
    { MALICE_DISPERSION, Ov002_AiCanDiscardToHitMoreOpposingSlots },
    { SPELL_PURIFICATION, Ov002_AiCanDiscardToHitMoreOpposingSlots },
    { XING_ZHEN_HU, Ov002_AiRepliesWithXingZhenHu },
    { DISTURBANCE_STRATEGY, Ov002_AiRepliesWithDisturbanceStrategy },
    { SUPER_REJUVENATION, Ov002_AiRepliesWithSuperRejuvenation },
    { ETERNAL_DREAD, Ov002_AiRepliesWithEternalDread },
    { FOSSIL_EXCAVATION, Ov002_AiRepliesWithFossilExcavation },
    { VOLCANIC_ERUPTION, Ov002_AiRepliesWithVolcanicEruption },
    { BUBBLE_ILLUSION, Ov002_AiRepliesWithBubbleIllusion },
    { ORDER_TO_SMASH, Ov002_AiRepliesWithOrderToSmash },
    { CHAIN_HEALING, Ov002_AiHasLinkToReplyTo },
    { CHAIN_DETONATION, Ov002_AiHasLinkToReplyTo },
    { CHAIN_STRIKE, Ov002_AiHasLinkToReplyTo },
};
