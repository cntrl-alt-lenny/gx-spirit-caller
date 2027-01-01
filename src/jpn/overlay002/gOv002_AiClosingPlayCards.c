/* gOv002_AiClosingPlayCards: the computer's tests before it uses a card in its own turn
 * (Ov002_AiRunClosingPlays). */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai_event.h"

extern CardFunction Ov002_AiUsesMesmericControl;
extern CardFunction Ov002_AiUsesTheDarkDoor;
extern CardFunction Ov002_AiUsesGroundCollapse;
extern CardFunction Ov002_AiUsesBurningLand;
extern CardFunction Ov002_AiUsesInfiniteCards;
extern CardFunction Ov002_AiUsesSpiritualEnergySettleMachine;
extern CardFunction Ov002_AiUsesMirageOfNightmare;
extern CardFunction Ov002_AiUsesMassDriver;
extern CardFunction Ov002_AiNeedsAttackProtection;
extern CardFunction Ov002_AiUsesInsectBarrier;
extern CardFunction Ov002_AiHasFaceDownFlipMonster;
extern CardFunction Ov002_AiUsesHieroglyphLithograph;
extern CardFunction Ov002_AiUsesRoyalTribute;
extern CardFunction Ov002_AiUsesWaveMotionCannon;
extern CardFunction Ov002_AiUsesLastWill;
extern CardFunction Ov002_AiUsesLevelLimitAreaB;
extern CardFunction Ov002_AiUsesEarthquake;
extern CardFunction Ov002_AiShouldTributeForHalfAttack;
extern CardFunction Ov002_AiShouldTributeForFixedDamage;
extern CardFunction Ov002_AiUsesSuperConductorTyranno;
extern CardFunction Ov002_AiUsesCard5516;
extern CardFunction Ov002_AiUsesCard6113;
extern CardFunction Ov002_AiUsesChaosEmperorDragonEnvoyOfTheEnd;
extern CardFunction Ov002_AiUsesShiftingShadows;
extern CardFunction Ov002_AiUsesThunderCrash;

const CardFunctionEntry gOv002_AiClosingPlayCards[87] = {
    { 0x1527, Ov002_AiAlwaysAcceptCard },
    { SWARM_OF_SCARABS, Ov002_AiAlwaysAcceptCard },
    { SWARM_OF_LOCUSTS, Ov002_AiAlwaysAcceptCard },
    { 0x152c, Ov002_AiAlwaysAcceptCard },
    { 0x152d, Ov002_AiAlwaysAcceptCard },
    { GUARDIAN_SPHINX, Ov002_AiAlwaysAcceptCard },
    { 0x1533, Ov002_AiAlwaysAcceptCard },
    { 0x1535, Ov002_AiAlwaysAcceptCard },
    { STEALTH_BIRD, Ov002_AiAlwaysAcceptCard },
    { 0x186e, Ov002_AiAlwaysAcceptCard },
    { MOAI_INTERCEPTOR_CANNONS, Ov002_AiAlwaysAcceptCard },
    { 0x18ba, Ov002_AiAlwaysAcceptCard },
    { 0x18bb, Ov002_AiAlwaysAcceptCard },
    { 0x18bd, Ov002_AiAlwaysAcceptCard },
    { 0x19f1, Ov002_AiAlwaysAcceptCard },
    { CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END, Ov002_AiUsesChaosEmperorDragonEnvoyOfTheEnd },
    { SUPER_CONDUCTOR_TYRANNO, Ov002_AiUsesSuperConductorTyranno },
    { CANNON_SOLDIER, Ov002_AiShouldTributeForFixedDamage },
    { TOON_CANNON_SOLDIER, Ov002_AiShouldTributeForFixedDamage },
    { 0x158c, Ov002_AiUsesCard5516 },
    { CATAPULT_TURTLE, Ov002_AiShouldTributeForHalfAttack },
    { 0x1855, Ov002_AiShouldTributeForHalfAttack },
    { 0x17e1, Ov002_AiUsesCard6113 },
    { MASS_DRIVER, Ov002_AiShouldTributeForFixedDamage },
    { MAGICAL_BLAST, Ov002_AiUsesMagicalBlast },
    { THUNDER_CRASH, Ov002_AiUsesThunderCrash },
    { STRAY_LAMBS, Ov002_AiAlwaysAcceptCard },
    { ELEMENTAL_RECHARGE, Ov002_AiAlwaysAcceptCard },
    { EARTHQUAKE, Ov002_AiUsesEarthquake },
    { BOOK_OF_TAIYOU, Ov002_AiHasFaceDownFlipMonster },
    { DESERT_SUNLIGHT, Ov002_AiHasFaceDownFlipMonster },
    { FINAL_COUNTDOWN, Ov002_AiLacksMatchingPlayerEffect },
    { LAST_WILL, Ov002_AiUsesLastWill },
    { MESMERIC_CONTROL, Ov002_AiUsesMesmericControl },
    { HIEROGLYPH_LITHOGRAPH, Ov002_AiUsesHieroglyphLithograph },
    { ROYAL_TRIBUTE, Ov002_AiUsesRoyalTribute },
    { GERM_INFECTION, Ov002_AiShouldEquipOpposingMonster },
    { PARALYZING_POTION, Ov002_AiShouldEquipOpposingMonster },
    { MASK_OF_THE_ACCURSED, Ov002_AiShouldEquipOpposingMonster },
    { EKIBYO_DRAKMORD, Ov002_AiShouldEquipOpposingMonster },
    { RING_OF_MAGNETISM, Ov002_AiAcceptsEquipOnStrongMonster },
    { WAVE_MOTION_CANNON, Ov002_AiUsesWaveMotionCannon },
    { YELLOW_LUSTER_SHIELD, Ov002_AiAcceptsFieldDuplicate },
    { ECTOPLASMER, Ov002_AiAcceptsFieldDuplicate },
    { CONTINUOUS_DESTRUCTION_PUNCH, Ov002_AiAcceptsFieldDuplicate },
    { CONVULSION_OF_NATURE, Ov002_AiAcceptsFieldDuplicate },
    { STUMBLING, Ov002_AiAcceptsFieldDuplicate },
    { PRECIOUS_CARDS_FROM_BEYOND, Ov002_AiAcceptsFieldDuplicate },
    { D_D_BORDERLINE, Ov002_AiAcceptsFieldDuplicate },
    { DIFFERENT_DIMENSION_CAPSULE, Ov002_AiHasListableCards },
    { RETURN_OF_THE_DOOMED, Ov002_AiHasListableCards },
    { SWORDS_OF_REVEALING_LIGHT, Ov002_AiNeedsAttackProtection },
    { NIGHTMARE_S_STEELCAGE, Ov002_AiNeedsAttackProtection },
    { SWORDS_OF_CONCEALING_LIGHT, Ov002_AiNeedsAttackProtection },
    { MESSENGER_OF_PEACE, Ov002_AiNeedsAttackProtection },
    { SHIFTING_SHADOWS, Ov002_AiUsesShiftingShadows },
    { GRAVEKEEPERS_SERVANT, Ov002_AiAlwaysAcceptCard },
    { TOLL, Ov002_AiAlwaysAcceptCard },
    { CARD_7, Ov002_AiAlwaysAcceptCard },
    { GROUND_COLLAPSE, Ov002_AiUsesGroundCollapse },
    { BURNING_LAND, Ov002_AiUsesBurningLand },
    { THE_DARK_DOOR, Ov002_AiUsesTheDarkDoor },
    { INSECT_BARRIER, Ov002_AiUsesInsectBarrier },
    { INFINITE_CARDS, Ov002_AiUsesInfiniteCards },
    { MASS_DRIVER, Ov002_AiUsesMassDriver },
    { JAM_BREEDING_MACHINE, Ov002_AiAcceptsFieldDuplicate },
    { MASK_OF_DISPEL, Ov002_AiHasFittingOpposingSlot },
    { DANGEROUS_MACHINE_TYPE_6, Ov002_AiAcceptsFieldDuplicate },
    { SENRI_EYE, Ov002_AiAcceptsFieldDuplicate },
    { LEVEL_LIMIT_AREA_B, Ov002_AiUsesLevelLimitAreaB },
    { HEART_OF_THE_UNDERDOG, Ov002_AiAcceptsFieldDuplicate },
    { VENGEFUL_BOG_SPIRIT, Ov002_AiAcceptsFieldDuplicate },
    { DARK_SNAKE_SYNDROME, Ov002_AiAcceptsFieldDuplicate },
    { TWO_MAN_CELL_BATTLE, Ov002_AiAcceptsFieldDuplicate },
    { MIRAGE_OF_NIGHTMARE, Ov002_AiUsesMirageOfNightmare },
    { SPIRITUAL_ENERGY_SETTLE_MACHINE, Ov002_AiUsesSpiritualEnergySettleMachine },
    { NON_SPELLCASTING_AREA, Ov002_AiAcceptsFieldDuplicate },
    { 0x1760, Ov002_AiAcceptsFieldDuplicate },
    { MARSHMALLON_GLASSES, Ov002_AiAcceptsFieldDuplicate },
    { BLESSINGS_OF_THE_NILE, Ov002_AiAcceptsFieldDuplicate },
    { MOKEY_MOKEY_SMACKDOWN, Ov002_AiAcceptsFieldDuplicate },
    { SPIRAL_SPEAR_STRIKE, Ov002_AiAcceptsFieldDuplicate },
    { 0x1971, Ov002_AiAcceptsFieldDuplicate },
    { SPRING_OF_REBIRTH, Ov002_AiAcceptsFieldDuplicate },
    { WEAPON_CHANGE, Ov002_AiAcceptsFieldDuplicate },
    { MAGIC_REFLECTOR, Ov002_AiAlwaysAcceptCard },
    { CHAIN_ENERGY, Ov002_AiAlwaysAcceptCard },
};
