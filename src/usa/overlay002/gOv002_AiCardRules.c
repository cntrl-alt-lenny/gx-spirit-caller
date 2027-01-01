/* gOv002_AiCardRules: the computer's tests before it uses a card in its own turn
 * (Ov002_AiTryMonsterReply, Ov002_AiTryEffectsAndFlips). */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_prediction.h"

extern CardFunction Ov002_AiHasFittingOwnSlot;
extern CardFunction Ov002_AiUsesCard6643;
extern CardFunction Ov002_AiUsesGravediggerGhoul;
extern CardFunction Ov002_AiUsesMultiplicationOfAnts;
extern CardFunction Ov002_AiUsesInsectImitation;
extern CardFunction Ov002_AiUsesCreatureSwap;
extern CardFunction Ov002_AiUsesMusteringOfTheDarkScorpions;
extern CardFunction Ov002_AiUsesMonsterGate;
extern CardFunction Ov002_AiUsesDustBarrier;
extern CardFunction Ov002_AiUsesALegendaryOcean;
extern CardFunction Ov002_AiUsesHarpiesHuntingGround;
extern CardFunction Ov002_AiUsesTribeInfectingVirus;
extern CardFunction Ov002_AiCanEquipOrListCards;
extern CardFunction Ov002_AiUsesChthonianAlliance;
extern CardFunction Ov002_AiUsesArchfiendsOath;
extern CardFunction Ov002_AiHasAtMostSixHandCards;
extern CardFunction Ov002_AiUsesMakiu;
extern CardFunction Ov002_AiUsesCard5757;
extern CardFunction Ov002_AiUsesInfernoFireBlast;
extern CardFunction Ov002_AiUsesAnte;
extern CardFunction Ov002_AiUsesFiendsSanctuary;
extern CardFunction Ov002_AiUsesMisfortune;
extern CardFunction Ov002_AiCanWinWithHalfBaseAttack;
extern CardFunction Ov002_AiUsesCard5178;
extern CardFunction Ov002_AiUsesCard5189;
extern CardFunction Ov002_AiUsesCard6262;
extern CardFunction Ov002_AiUsesCallOfTheMummy;
extern CardFunction Ov002_AiUsesToonTableOfContents;
extern CardFunction Ov002_AiUsesExcavationOfMageStones;
extern CardFunction Ov002_AiUsesLevelUp;
extern CardFunction Ov002_AiUsesMachineDuplication;
extern CardFunction Ov002_AiUsesJadeInsectWhistle;
extern CardFunction Ov002_AiUsesMetalReflectSlime;
extern CardFunction Ov002_AiUsesMetamorphosis;
extern CardFunction Ov002_AiUsesMonsterReincarnation;
extern CardFunction Ov002_AiUsesOverpoweringEye;
extern CardFunction Ov002_AiHasFittingBorrowedMonster;
extern CardFunction Ov002_AiUsesTimeWizard;
extern CardFunction Ov002_AiUsesJowgenTheSpiritualist;
extern CardFunction Ov002_AiUsesAmazonArcher;
extern CardFunction Ov002_AiChooseDifferentEffectMonster;
extern CardFunction Ov002_AiUsesCard4919;
extern CardFunction Ov002_AiUsesValkyrionTheMagnaWarrior;
extern CardFunction Ov002_AiUsesCyberStein;
extern CardFunction Ov002_AiUsesGoddessOfWhim;
extern CardFunction Ov002_AiUsesChironTheMage;
extern CardFunction Ov002_AiUsesCard6414;
extern CardFunction Ov002_AiUsesCard5972;
extern CardFunction Ov002_AiUsesXYZDragonCannon;
extern CardFunction Ov002_AiUsesCard6483;
extern CardFunction Ov002_AiUsesDestroyFittingSlots;
extern CardFunction Ov002_AiUsesCard6250;
extern CardFunction Ov002_AiUsesCard6376;
extern CardFunction Ov002_AiHasFlipTargetAfterPlacement;
extern CardFunction Ov002_AiShouldChangeEquipState;
extern CardFunction Ov002_AiUsesBreakerTheMagicalWarrior;
extern CardFunction Ov002_AiUsesCard5951;
extern CardFunction Ov002_AiUsesGearGolemTheMovingFortress;
extern CardFunction Ov002_AiShouldRemoveInsteadOfAttacking;
extern CardFunction Ov002_AiUsesDiffusionWaveMotion;
extern CardFunction Ov002_AiUsesCard5787;
extern CardFunction Ov002_AiUsesDarkScorpionCombination;
extern CardFunction Ov002_AiUsesArmedDragonLV5;
extern CardFunction Ov002_AiUsesArmedDragonLV7;
extern CardFunction Ov002_AiUsesArmedDragonLV10;
extern CardFunction Ov002_AiUsesCard6197;
extern CardFunction Ov002_AiOpponentHasMonsters;
extern CardFunction Ov002_AiUsesCard5384;
extern CardFunction Ov002_AiUsesCard6264;
extern CardFunction Ov002_AiUsesHandOfNephthys;
extern CardFunction Ov002_AiUsesElementalHeroTempest;
extern CardFunction Ov002_AiUsesRavielLordOfPhantasms;
extern CardFunction Ov002_AiUsesCard5976;
extern CardFunction Ov002_AiUsesCard5564;
extern CardFunction Ov002_AiUsesCard6772;
extern CardFunction Ov002_AiUsesNeoSpacianAquaDolphin;
extern CardFunction Ov002_AiUsesFeatherShot;
extern CardFunction Ov002_AiUsesHHeatedHeart;
extern CardFunction Ov002_AiUsesFakeHero;
extern CardFunction Ov002_AiUsesHystericParty;
extern CardFunction Ov002_AiUsesMiracleJurassicEgg;
extern CardFunction Ov002_AiUsesCelestialTransformation;
extern CardFunction Ov002_AiUsesAncientGearDrill;
extern CardFunction Ov002_AiUsesTimidity;
extern CardFunction Ov002_AiUsesCard6160;
extern CardFunction Ov002_AiUsesCard6392;
extern CardFunction Ov002_AiUsesObeliskTheTormentor;

const CardFunctionEntry gOv002_AiCardRules[276] = {
    { MOOYAN_CURRY, Ov002_AiShouldGainLife },
    { RED_MEDICINE, Ov002_AiShouldGainLife },
    { GOBLIN_S_SECRET_REMEDY, Ov002_AiShouldGainLife },
    { SOUL_OF_THE_PURE, Ov002_AiShouldGainLife },
    { DIAN_KETO_THE_CURE_MASTER, Ov002_AiShouldGainLife },
    { BLUE_MEDICINE, Ov002_AiShouldGainLife },
    { RAIN_OF_MERCY, Ov002_AiShouldGainLife },
    { POISON_OF_THE_OLD_MAN, Ov002_AiShouldGainLife },
    { FLASH_OF_THE_FORBIDDEN_SPELL, Ov002_AiAlwaysAcceptCard },
    { CHAOS_GREED, Ov002_AiAlwaysAcceptCard },
    { POT_OF_GREED, Ov002_AiHasAtMostSixHandCards },
    { POT_OF_AVARICE, Ov002_AiHasAtMostSixHandCards },
    { UPSTART_GOBLIN, Ov002_AiAlwaysAcceptCard },
    { JAR_OF_GREED, Ov002_AiAlwaysAcceptCard },
    { CORPSE_OF_YATA_GARASU, Ov002_AiAlwaysAcceptCard },
    { SEALED_GOLD_COFFER, Ov002_AiAlwaysAcceptCard },
    { THE_FLUTE_OF_SUMMONING_DRAGON, Ov002_AiAlwaysAcceptCard },
    { THE_LAW_OF_THE_NORMAL, Ov002_AiAlwaysAcceptCard },
    { BURST_STREAM_OF_DESTRUCTION, Ov002_AiAlwaysAcceptCard },
    { THOUSAND_KNIVES, Ov002_AiAlwaysAcceptCard },
    { DARK_MAGIC_ATTACK, Ov002_AiAlwaysAcceptCard },
    { OJAMA_DELTA_HURRICANE, Ov002_AiAlwaysAcceptCard },
    { DES_CROAKING, Ov002_AiAlwaysAcceptCard },
    { ELEGANT_EGOTIST, Ov002_AiAlwaysAcceptCard },
    { CONTRACT_WITH_EXODIA, Ov002_AiAlwaysAcceptCard },
    { SALVAGE, Ov002_AiAlwaysAcceptCard },
    { DARK_FACTORY_OF_MASS_PRODUCTION, Ov002_AiAlwaysAcceptCard },
    { SOUL_REVERSAL, Ov002_AiAlwaysAcceptCard },
    { FAIRY_OF_THE_SPRING, Ov002_AiAlwaysAcceptCard },
    { MEGA_TON_MAGICAL_CANNON, Ov002_AiAlwaysAcceptCard },
    { FENGSHENG_MIRROR, Ov002_AiAlwaysAcceptCard },
    { 0x15ef, Ov002_AiAlwaysAcceptCard },
    { EMBLEM_OF_DRAGON_DESTROYER, Ov002_AiAlwaysAcceptCard },
    { CONTACT, Ov002_AiAlwaysAcceptCard },
    { MAGNET_CIRCLE_LV2, Ov002_AiAlwaysAcceptCard },
    { TAIL_SWIPE, Ov002_AiAlwaysAcceptCard },
    { ANCIENT_GEAR_WORKSHOP, Ov002_AiAlwaysAcceptCard },
    { D_SPIRIT, Ov002_AiAlwaysAcceptCard },
    { E_EMERGENCY_CALL, Ov002_AiHasListableCards },
    { REINFORCEMENT_OF_THE_ARMY, Ov002_AiHasListableCards },
    { THE_WARRIOR_RETURNING_ALIVE, Ov002_AiHasListableCards },
    { DEDICATION_THROUGH_LIGHT_AND_DARKNESS, Ov002_AiHasListableCards },
    { 0x187e, Ov002_AiHasListableCards },
    { SAGES_STONE, Ov002_AiHasListableCards },
    { BONDING_H2O, Ov002_AiHasListableCards },
    { GATHER_YOUR_MIND, Ov002_AiHasListableCards },
    { HERO_FLASH, Ov002_AiHasListableCards },
    { MULTIPLY, Ov002_AiAlwaysAcceptCard },
    { THE_GRAVEYARD_IN_THE_FOURTH_DIMENSION, Ov002_AiAlwaysAcceptCard },
    { STAMPING_DESTRUCTION, Ov002_AiHasFittingOpposingSlot },
    { R_RIGHTEOUS_JUSTICE, Ov002_AiHasFittingOpposingSlot },
    { DOUBLE_SNARE, Ov002_AiHasFittingOpposingSlot },
    { FIENDS_SANCTUARY, Ov002_AiUsesFiendsSanctuary },
    { MISFORTUNE, Ov002_AiUsesMisfortune },
    { ANCIENT_GEAR_EXPLOSIVE, Ov002_AiCanWinWithHalfBaseAttack },
    { LINEAR_ACCELERATOR_CANNON, Ov002_AiCanWinWithHalfBaseAttack },
    { 0x143a, Ov002_AiUsesCard5178 },
    { 0x1445, Ov002_AiUsesCard5189 },
    { 0x167d, Ov002_AiUsesCard5757 },
    { MAKIU, Ov002_AiUsesMakiu },
    { INFERNO_FIRE_BLAST, Ov002_AiUsesInfernoFireBlast },
    { ANTE, Ov002_AiUsesAnte },
    { THOUSAND_ENERGY, Ov002_AiLacksMatchingPlayerEffect },
    { TRIANGLE_POWER, Ov002_AiLacksMatchingPlayerEffect },
    { TRIANGLE_ECSTASY_SPARK, Ov002_AiLacksMatchingPlayerEffect },
    { FRONTLINE_BASE, Ov002_AiAcceptsFieldDuplicate },
    { CALL_OF_THE_MUMMY, Ov002_AiUsesCallOfTheMummy },
    { CATHEDRAL_OF_NOBLES, Ov002_AiUsesCathedralOfNobles },
    { TOON_TABLE_OF_CONTENTS, Ov002_AiUsesToonTableOfContents },
    { FOOLISH_BURIAL, Ov002_AiAlwaysAcceptCard },
    { PITCH_BLACK_POWER_STONE, Ov002_AiHasFittingOwnSlot },
    { COMMON_SOUL, Ov002_AiHasFittingOwnSlot },
    { METAL_REFLECT_SLIME, Ov002_AiUsesMetalReflectSlime },
    { METAMORPHOSIS, Ov002_AiUsesMetamorphosis },
    { JADE_INSECT_WHISTLE, Ov002_AiUsesJadeInsectWhistle },
    { CREATURE_SWAP, Ov002_AiUsesCreatureSwap },
    { GIFT_OF_THE_MARTYR, Ov002_AiHasFittingBorrowedMonster },
    { ALTAR_FOR_TRIBUTE, Ov002_AiHasFittingBorrowedMonster },
    { OVERPOWERING_EYE, Ov002_AiUsesOverpoweringEye },
    { MONSTER_REINCARNATION, Ov002_AiUsesMonsterReincarnation },
    { MULTIPLICATION_OF_ANTS, Ov002_AiUsesMultiplicationOfAnts },
    { EXCAVATION_OF_MAGE_STONES, Ov002_AiUsesExcavationOfMageStones },
    { LEVEL_UP, Ov002_AiUsesLevelUp },
    { MACHINE_DUPLICATION, Ov002_AiUsesMachineDuplication },
    { DIFFUSION_WAVE_MOTION, Ov002_AiUsesDiffusionWaveMotion },
    { 0x169b, Ov002_AiUsesCard5787 },
    { DARK_SCORPION_COMBINATION, Ov002_AiUsesDarkScorpionCombination },
    { GRAVEDIGGER_GHOUL, Ov002_AiUsesGravediggerGhoul },
    { MONSTER_GATE, Ov002_AiUsesMonsterGate },
    { MUSTERING_OF_THE_DARK_SCORPIONS, Ov002_AiUsesMusteringOfTheDarkScorpions },
    { INSECT_IMITATION, Ov002_AiUsesInsectImitation },
    { DUST_BARRIER, Ov002_AiUsesDustBarrier },
    { SOUL_DEMOLITION, Ov002_AiAlwaysAcceptCard },
    { OJAMUSCLE, Ov002_AiHasFittingOwnSlot },
    { OWNERS_SEAL, Ov002_AiHasFittingOpposingSlot },
    { ANCIENT_GEAR_CASTLE, Ov002_AiAlwaysAcceptCard },
    { ANCIENT_GEAR_DRILL, Ov002_AiUsesAncientGearDrill },
    { TIMIDITY, Ov002_AiUsesTimidity },
    { HYSTERIC_PARTY, Ov002_AiUsesHystericParty },
    { CELESTIAL_TRANSFORMATION, Ov002_AiUsesCelestialTransformation },
    { BURST_RETURN, Ov002_AiHasNoFittingOwnSlot },
    { FAKE_HERO, Ov002_AiUsesFakeHero },
    { ARCHFIENDS_OATH, Ov002_AiUsesArchfiendsOath },
    { FEATHER_SHOT, Ov002_AiUsesFeatherShot },
    { H_HEATED_HEART, Ov002_AiUsesHHeatedHeart },
    { CHRYSALIS_DOLPHIN, Ov002_AiAlwaysAcceptCard },
    { 0x19bb, Ov002_AiAlwaysAcceptCard },
    { 0x15e0, Ov002_AiHasListableCards },
    { 0x1529, Ov002_AiHasListableCards },
    { CHRYSALIS_DOLPHIN, Ov002_AiHasListableCards },
    { 0x1820, Ov002_AiCanPayDiscard },
    { 0x1876, Ov002_AiUsesCard6262 },
    { 0x14b9, Ov002_AiHasFittingOwnSlot },
    { 0x1954, Ov002_AiAlwaysAcceptCard },
    { RELINQUISHED, Ov002_AiAlwaysAcceptCard },
    { THOUSAND_EYES_RESTRICT, Ov002_AiAlwaysAcceptCard },
    { BARREL_DRAGON, Ov002_AiAlwaysAcceptCard },
    { BLOWBACK_DRAGON, Ov002_AiAlwaysAcceptCard },
    { ROYAL_MAGICAL_LIBRARY, Ov002_AiAlwaysAcceptCard },
    { 0x19c8, Ov002_AiAlwaysAcceptCard },
    { URIA_LORD_OF_SEARING_FLAMES, Ov002_AiAlwaysAcceptCard },
    { VAMPIRE_GENESIS, Ov002_AiAlwaysAcceptCard },
    { RED_EYES_B_CHICK, Ov002_AiAlwaysAcceptCard },
    { 0x18f0, Ov002_AiAlwaysAcceptCard },
    { 0x1748, Ov002_AiAlwaysAcceptCard },
    { 0x1879, Ov002_AiAlwaysAcceptCard },
    { KAIBAMAN, Ov002_AiAlwaysAcceptCard },
    { 0x186f, Ov002_AiAlwaysAcceptCard },
    { 0x1482, Ov002_AiAlwaysAcceptCard },
    { 0x16c4, Ov002_AiAlwaysAcceptCard },
    { THE_LIGHT_HEX_SEALED_FUSION, Ov002_AiAlwaysAcceptCard },
    { THE_DARK_HEX_SEALED_FUSION, Ov002_AiAlwaysAcceptCard },
    { THE_EARTH_HEX_SEALED_FUSION, Ov002_AiAlwaysAcceptCard },
    { 0x1821, Ov002_AiAlwaysAcceptCard },
    { ORCA_MEGA_FORTRESS_OF_DARKNESS, Ov002_AiAlwaysAcceptCard },
    { 0x191e, Ov002_AiAlwaysAcceptCard },
    { 0x18a3, Ov002_AiAlwaysAcceptCard },
    { 0x1a96, Ov002_AiAlwaysAcceptCard },
    { 0x1a1e, Ov002_AiAlwaysAcceptCard },
    { 0x1790, Ov002_AiAlwaysAcceptCard },
    { DESTINY_HERO_DIAMOND_DUDE, Ov002_AiAlwaysAcceptCard },
    { CYBER_LASER_DRAGON, Ov002_AiHasFittingOpposingSlot },
    { ELEMENTAL_HERO_THUNDER_GIANT, Ov002_AiHasFittingOpposingSlot },
    { 0x1962, Ov002_AiHasFittingOpposingSlot },
    { 0x14b8, Ov002_AiHasFittingOpposingSlot },
    { 0x178f, Ov002_AiHasFittingOpposingSlot },
    { 0x1a6d, Ov002_AiHasFittingOpposingSlot },
    { 0x1a09, Ov002_AiCanPayDiscard },
    { XY_DRAGON_CANNON, Ov002_AiCanPayDiscard },
    { XZ_TANK_CANNON, Ov002_AiCanPayDiscard },
    { YZ_TANK_DRAGON, Ov002_AiCanPayDiscard },
    { ELEMENTAL_HERO_AQUA_NEOS, Ov002_AiCanPayDiscard },
    { CHIRON_THE_MAGE, Ov002_AiUsesChironTheMage },
    { 0x190e, Ov002_AiUsesCard6414 },
    { 0x1754, Ov002_AiUsesCard5972 },
    { XYZ_DRAGON_CANNON, Ov002_AiUsesXYZDragonCannon },
    { 0x19f3, Ov002_AiUsesCard6643 },
    { 0x1953, Ov002_AiUsesCard6483 },
    { 0x186a, Ov002_AiUsesCard6250 },
    { 0x18e8, Ov002_AiUsesCard6376 },
    { 0x1707, Ov002_AiUsesDestroyFittingSlots },
    { 0x1695, Ov002_AiUsesDestroyFittingSlots },
    { DEMISE_KING_OF_ARMAGEDDON, Ov002_AiUsesDestroyFittingSlots },
    { GODDESS_OF_WHIM, Ov002_AiUsesGoddessOfWhim },
    { SWARM_OF_SCARABS, Ov002_AiHasFlipTargetAfterPlacement },
    { SWARM_OF_LOCUSTS, Ov002_AiHasFlipTargetAfterPlacement },
    { BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, Ov002_AiShouldRemoveInsteadOfAttacking },
    { CHAOS_SORCERER, Ov002_AiShouldRemoveInsteadOfAttacking },
    { ABYSS_SOLDIER, Ov002_AiIsBehindOrHasPriorityTarget },
    { SKILLED_DARK_MAGICIAN, Ov002_AiHasListableCards },
    { 0x1610, Ov002_AiHasListableCards },
    { 0x1900, Ov002_AiHasListableCards },
    { TIME_WIZARD, Ov002_AiUsesTimeWizard },
    { JOWGEN_THE_SPIRITUALIST, Ov002_AiUsesJowgenTheSpiritualist },
    { AMAZON_ARCHER, Ov002_AiUsesAmazonArcher },
    { 0x144c, Ov002_AiChooseDifferentEffectMonster },
    { THE_FORGIVING_MAIDEN, Ov002_AiChooseDifferentEffectMonster },
    { 0x1337, Ov002_AiUsesCard4919 },
    { VALKYRION_THE_MAGNA_WARRIOR, Ov002_AiUsesValkyrionTheMagnaWarrior },
    { CYBER_STEIN, Ov002_AiUsesCyberStein },
    { TRIBE_INFECTING_VIRUS, Ov002_AiUsesTribeInfectingVirus },
    { EXILED_FORCE, Ov002_AiHasFittingOpposingSlot },
    { 0x164b, Ov002_AiOpponentHasMonsters },
    { OBELISK_THE_TORMENTOR, Ov002_AiUsesObeliskTheTormentor },
    { BREAKER_THE_MAGICAL_WARRIOR, Ov002_AiUsesBreakerTheMagicalWarrior },
    { HANNIBAL_NECROMANCER, Ov002_AiHasFittingOpposingSlot },
    { GEAR_GOLEM_THE_MOVING_FORTRESS, Ov002_AiUsesGearGolemTheMovingFortress },
    { 0x1741, Ov002_AiHasListableCards },
    { 0x173f, Ov002_AiUsesCard5951 },
    { ARMED_DRAGON_LV10, Ov002_AiUsesArmedDragonLV10 },
    { ARMED_DRAGON_LV7, Ov002_AiUsesArmedDragonLV7 },
    { ARMED_DRAGON_LV5, Ov002_AiUsesArmedDragonLV5 },
    { 0x1835, Ov002_AiUsesCard6197 },
    { 0x1696, Ov002_AiOpponentHasMonsters },
    { 0x1878, Ov002_AiUsesCard6264 },
    { 0x1507, Ov002_AiOpponentHasMonsters },
    { 0x1508, Ov002_AiUsesCard5384 },
    { HAND_OF_NEPHTHYS, Ov002_AiUsesHandOfNephthys },
    { ELEMENTAL_HERO_TEMPEST, Ov002_AiUsesElementalHeroTempest },
    { RAVIEL_LORD_OF_PHANTASMS, Ov002_AiUsesRavielLordOfPhantasms },
    { 0x1758, Ov002_AiUsesCard5976 },
    { 0x1810, Ov002_AiUsesCard6160 },
    { 0x18f8, Ov002_AiUsesCard6392 },
    { 0x15bc, Ov002_AiUsesCard5564 },
    { 0x1a74, Ov002_AiUsesCard6772 },
    { NEO_SPACIAN_AQUA_DOLPHIN, Ov002_AiUsesNeoSpacianAquaDolphin },
    { MIRACLE_JURASSIC_EGG, Ov002_AiUsesMiracleJurassicEgg },
    { Y_DRAGON_HEAD, Ov002_AiShouldChangeEquipState },
    { Z_METAL_TANK, Ov002_AiShouldChangeEquipState },
    { 0x15ce, Ov002_AiShouldChangeEquipState },
    { 0x15cf, Ov002_AiShouldChangeEquipState },
    { 0x15d1, Ov002_AiShouldChangeEquipState },
    { 0x15d3, Ov002_AiShouldChangeEquipState },
    { 0x15d5, Ov002_AiShouldChangeEquipState },
    { 0x15d6, Ov002_AiShouldChangeEquipState },
    { 0x15d7, Ov002_AiShouldChangeEquipState },
    { KOITSU, Ov002_AiShouldChangeEquipState },
    { 0x1693, Ov002_AiShouldChangeEquipState },
    { HEAVY_MECH_SUPPORT_PLATFORM, Ov002_AiShouldChangeEquipState },
    { 0x1916, Ov002_AiShouldChangeEquipState },
    { DOITSU, Ov002_AiShouldChangeEquipState },
    { 0x194b, Ov002_AiShouldChangeEquipState },
    { FLINT, Ov002_AiShouldEquipOpposingMonster },
    { NITRO_UNIT, Ov002_AiShouldEquipOpposingMonster },
    { MAGICAL_LABYRINTH, Ov002_AiCanEquipOrListCards },
    { 0x143c, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { AMPLIFIER, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { FAIRY_METEOR_CRUSH, Ov002_AiAcceptsEquipOnStrongMonster },
    { RAREGOLD_ARMOR, Ov002_AiAcceptsEquipOnStrongMonster },
    { TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { FUHMA_SHURIKEN, Ov002_AiHasOwnEquipTarget },
    { BUBBLE_BLASTER, Ov002_AiHasOwnEquipTarget },
    { CYCLONE_BOOMERANG, Ov002_AiHasOwnEquipTarget },
    { NECKLACE_OF_COMMAND, Ov002_AiHasOwnEquipTarget },
    { ANCIENT_GEAR_FIST, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x19d8, Ov002_AiCanEquipOrListCards },
    { CHTHONIAN_ALLIANCE, Ov002_AiUsesChthonianAlliance },
    { COCOON_OF_EVOLUTION, Ov002_AiHasFittingOwnSlot },
    { A_LEGENDARY_OCEAN, Ov002_AiUsesALegendaryOcean },
    { HARPIES_HUNTING_GROUND, Ov002_AiUsesHarpiesHuntingGround },
    { FOREST, Ov002_AiCanReplaceDifferentFieldSpell },
    { WASTELAND, Ov002_AiCanReplaceDifferentFieldSpell },
    { MOUNTAIN, Ov002_AiCanReplaceDifferentFieldSpell },
    { SOGEN, Ov002_AiCanReplaceDifferentFieldSpell },
    { UMI, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { YAMI, Ov002_AiCanReplaceDifferentFieldSpell },
    { CHORUS_OF_SANCTUARY, Ov002_AiCanReplaceDifferentFieldSpell },
    { GAIA_POWER, Ov002_AiCanReplaceDifferentFieldSpell },
    { UMIIRUKA, Ov002_AiCanReplaceDifferentFieldSpell },
    { MOLTEN_DESTRUCTION, Ov002_AiCanReplaceDifferentFieldSpell },
    { RISING_AIR_CURRENT, Ov002_AiCanReplaceDifferentFieldSpell },
    { LUMINOUS_SPARK, Ov002_AiCanReplaceDifferentFieldSpell },
    { MYSTIC_PLASMA_ZONE, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x143e, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1443, Ov002_AiCanReplaceDifferentFieldSpell },
    { ARRAY_OF_REVEALING_LIGHT, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { NECROVALLEY, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { PANDEMONIUM, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { THE_SANCTUARY_IN_THE_SKY, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { CENTRIFUGAL_FIELD, Ov002_AiCanReplaceDifferentFieldSpell },
    { SKYSCRAPER, Ov002_AiCanReplaceDifferentFieldSpell },
    { CANYON, Ov002_AiCanReplaceDifferentFieldSpell },
    { CLOCK_TOWER_PRISON, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { DARK_CITY, Ov002_AiCanReplaceDifferentFieldSpell },
    { NEO_SPACE, Ov002_AiCanReplaceDifferentFieldSpell },
    { JURASSIC_WORLD, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { VEHICROID_CONNECTION_ZONE, Ov002_AiAlwaysAcceptCard },
    { POLYMERIZATION, Ov002_AiAlwaysAcceptCard },
    { 0x1303, Ov002_AiAlwaysAcceptCard },
    { POWER_BOND, Ov002_AiAlwaysAcceptCard },
    { FUSION_GATE, Ov002_AiShouldActivateFieldEffect },
    { MIRACLE_FUSION, Ov002_AiAlwaysAcceptCard },
    { DRAGONS_MIRROR, Ov002_AiAlwaysAcceptCard },
    { FUSION_RECOVERY, Ov002_AiAlwaysAcceptCard },
    { FUTURE_FUSION, Ov002_AiAlwaysAcceptCard },
    { OVERLOAD_FUSION, Ov002_AiAlwaysAcceptCard },
};
