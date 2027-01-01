/* gOv002_AiMainPhaseOneCards: the computer's tests before it uses a card in its own turn
 * (Ov002_AiUsesGraverobber, Ov002_AiTryMainPhaseOneCards). */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"

extern CardFunction Ov002_AiUsesDestinyHeroDasher;
extern CardFunction Ov002_AiUsesBlackIllusionRitual;
extern CardFunction Ov002_AiUsesSpecialHurricane;
extern CardFunction Ov002_AiShouldClearOpposingMonsters;
extern CardFunction Ov002_AiShouldRemoveSelectedMonster;
extern CardFunction Ov002_AiUsesFinalDestiny;
extern CardFunction Ov002_AiUsesSoulExchange;
extern CardFunction Ov002_AiUsesShareThePain;
extern CardFunction Ov002_AiUsesMysticBox;
extern CardFunction Ov002_AiUsesFallingDown;
extern CardFunction Ov002_AiUsesMindControl;
extern CardFunction Ov002_AiUsesMonsterReborn;
extern CardFunction Ov002_AiUsesSilentFiend;
extern CardFunction Ov002_AiChooseWorthwhileRevival;
extern CardFunction Ov002_AiUsesTheShallowGrave;
extern CardFunction Ov002_AiUsesTributeDoll;
extern CardFunction Ov002_AiUsesDarkMagicCurtain;
extern CardFunction Ov002_AiUsesGraverobber;
extern CardFunction Ov002_AiUsesAncientGearFactory;
extern CardFunction Ov002_AiUsesStopDefense;
extern CardFunction Ov002_AiUsesCurseOfAnubis;
extern CardFunction Ov002_AiCanBeatAttackerInDefense;
extern CardFunction Ov002_AiCanBeatMonsterAfterPositionChange;
extern CardFunction Ov002_AiUsesReverseTrap;
extern CardFunction Ov002_AiUsesShieldSword;
extern CardFunction Ov002_AiUsesCardDestruction;
extern CardFunction Ov002_AiUsesExchange;
extern CardFunction Ov002_AiUsesMegamorph;
extern CardFunction Ov002_AiShouldRecoverPriorityCard;
extern CardFunction Ov002_AiUsesBlastWithChain;
extern CardFunction Ov002_AiUsesBusterRancher;
extern CardFunction Ov002_AiUsesHeartOfClearWater;
extern CardFunction Ov002_AiUsesBigEvolutionPill;
extern CardFunction Ov002_AiUsesRiryoku;
extern CardFunction Ov002_AiShouldReplaceHand;
extern CardFunction Ov002_AiUsesMagicalMallet;
extern CardFunction Ov002_AiUsesReturnFromTheDifferentDimension;
extern CardFunction Ov002_AiUsesBigWaveSmallWave;
extern CardFunction Ov002_AiUsesBeckoningLight;
extern CardFunction Ov002_AiChooseAndCheckListCardMinLevel5;
extern CardFunction Ov002_AiUsesCard5181;
extern CardFunction Ov002_AiUsesThePuppetMagicOfDarkRuler;
extern CardFunction Ov002_AiUsesBatteryCharger;

const CardFunctionEntry gOv002_AiMainPhaseOneCards[185] = {
    { GRACEFUL_CHARITY, Ov002_AiAlwaysAcceptCard },
    { FUSION_SAGE, Ov002_AiAlwaysAcceptCard },
    { SIXTH_SENSE, Ov002_AiAlwaysAcceptCard },
    { RECKLESS_GREED, Ov002_AiAlwaysAcceptCard },
    { DARK_PIERCING_LIGHT, Ov002_AiAlwaysAcceptCard },
    { WARRIOR_ELIMINATION, Ov002_AiHasNoFittingOwnSlot },
    { ETERNAL_REST, Ov002_AiHasNoFittingOwnSlot },
    { ACID_RAIN, Ov002_AiHasNoFittingOwnSlot },
    { ERADICATING_AEROSOL, Ov002_AiHasNoFittingOwnSlot },
    { BREATH_OF_LIGHT, Ov002_AiHasNoFittingOwnSlot },
    { ETERNAL_DRAUGHT, Ov002_AiHasNoFittingOwnSlot },
    { LAST_DAY_OF_WITCH, Ov002_AiHasNoFittingOwnSlot },
    { EXILE_OF_THE_WICKED, Ov002_AiHasNoFittingOwnSlot },
    { SPECIAL_HURRICANE, Ov002_AiUsesSpecialHurricane },
    { RAIGEKI, Ov002_AiShouldClearOpposingMonsters },
    { CHAOS_END, Ov002_AiShouldClearBothMonsterRows },
    { DARK_HOLE, Ov002_AiShouldClearBothMonsterRows },
    { ENCHANTED_ARROW, Ov002_AiAlwaysAcceptCard },
    { 0x1440, Ov002_AiAlwaysAcceptCard },
    { CHANGE_OF_HEART, Ov002_AiWantsOpponentForTribute },
    { BRAIN_CONTROL, Ov002_AiWantsOpponentForTribute },
    { 0x18c6, Ov002_AiWantsOpponentForTribute },
    { SOUL_EXCHANGE, Ov002_AiUsesSoulExchange },
    { SNATCH_STEAL, Ov002_AiUsesControlEquip },
    { FALLING_DOWN, Ov002_AiUsesFallingDown },
    { MIND_CONTROL, Ov002_AiUsesMindControl },
    { DRAGONS_GUNFIRE, Ov002_AiAlwaysAcceptCard },
    { HAMMER_SHOT, Ov002_AiShouldRemoveSelectedMonster },
    { TRIBUTE_TO_THE_DOOMED, Ov002_AiHasFittingOpposingSlot },
    { OFFERINGS_TO_THE_DOOMED, Ov002_AiHasFittingOpposingSlot },
    { SHIELD_CRASH, Ov002_AiHasFittingOpposingSlot },
    { DARK_WORLD_LIGHTNING, Ov002_AiHasFittingOpposingSlot },
    { SOUL_TAKER, Ov002_AiHasFittingOpposingSlot },
    { SHARE_THE_PAIN, Ov002_AiUsesShareThePain },
    { SMASHING_GROUND, Ov002_AiShouldRemoveSelectedMonster },
    { FISSURE, Ov002_AiShouldRemoveSelectedMonster },
    { MYSTIC_BOX, Ov002_AiUsesMysticBox },
    { DARK_CORE, Ov002_AiIsBehindOrHasPriorityTarget },
    { BACK_TO_SQUARE_ONE, Ov002_AiIsBehindOrHasPriorityTarget },
    { ROULETTE_BARREL, Ov002_AiAlwaysAcceptCard },
    { DIFFERENT_DIMENSION_GATE, Ov002_AiAlwaysAcceptCard },
    { ORDER_TO_CHARGE, Ov002_AiAlwaysAcceptCard },
    { LIGHTNING_VORTEX, Ov002_AiShouldClearOpposingMonsters },
    { BATTERY_CHARGER, Ov002_AiUsesBatteryCharger },
    { MONSTER_REBORN, Ov002_AiUsesMonsterReborn },
    { SILENT_FIEND, Ov002_AiUsesSilentFiend },
    { PREMATURE_BURIAL, Ov002_AiChooseWorthwhileRevival },
    { CALL_OF_THE_HAUNTED, Ov002_AiChooseWorthwhileRevival },
    { BOOK_OF_LIFE, Ov002_AiChooseWorthwhileRevival },
    { AUTONOMOUS_ACTION_UNIT, Ov002_AiChooseWorthwhileRevival },
    { SILENT_FIEND, Ov002_AiChooseWorthwhileRevival },
    { FULFILLMENT_OF_THE_CONTRACT, Ov002_AiChooseWorthwhileRevival },
    { RE_FUSION, Ov002_AiChooseWorthwhileRevival },
    { SYMBOL_OF_HERITAGE, Ov002_AiChooseWorthwhileRevival },
    { MIRACULOUS_DESCENT, Ov002_AiChooseWorthwhileRevival },
    { O_OVERSOUL, Ov002_AiChooseWorthwhileRevival },
    { THE_SHALLOW_GRAVE, Ov002_AiUsesTheShallowGrave },
    { TRIBUTE_DOLL, Ov002_AiUsesTributeDoll },
    { DARK_MAGIC_CURTAIN, Ov002_AiUsesDarkMagicCurtain },
    { DIMENSION_FUSION, Ov002_AiUsesMassSummonFromRemoved },
    { RETURN_FROM_THE_DIFFERENT_DIMENSION, Ov002_AiUsesReturnFromTheDifferentDimension },
    { LEVEL_MODULATION, Ov002_AiChooseAndCheckListCardMinLevel5 },
    { 0x1446, Ov002_AiChooseAndCheckListCardMinLevel5 },
    { 0x143d, Ov002_AiUsesCard5181 },
    { THE_PUPPET_MAGIC_OF_DARK_RULER, Ov002_AiUsesThePuppetMagicOfDarkRuler },
    { GRAVEROBBER, Ov002_AiUsesGraverobber },
    { PHOTON_GENERATOR_UNIT, Ov002_AiAlwaysAcceptCard },
    { 0x1a02, Ov002_AiAlwaysAcceptCard },
    { DESTINY_HERO_DASHER, Ov002_AiUsesDestinyHeroDasher },
    { COUNTER_CLEANER, Ov002_AiHasFittingOpposingSlot },
    { ANCIENT_GEAR_FACTORY, Ov002_AiUsesAncientGearFactory },
    { 0x1247, Ov002_AiAlwaysAcceptCard },
    { ZERA_RITUAL, Ov002_AiAlwaysAcceptCard },
    { BLACK_LUSTER_RITUAL, Ov002_AiAlwaysAcceptCard },
    { 0x1248, Ov002_AiAlwaysAcceptCard },
    { 0x124a, Ov002_AiAlwaysAcceptCard },
    { 0x124b, Ov002_AiAlwaysAcceptCard },
    { 0x124d, Ov002_AiAlwaysAcceptCard },
    { 0x125c, Ov002_AiAlwaysAcceptCard },
    { 0x125a, Ov002_AiAlwaysAcceptCard },
    { 0x125f, Ov002_AiAlwaysAcceptCard },
    { 0x125e, Ov002_AiAlwaysAcceptCard },
    { FORTRESS_WHALES_OATH, Ov002_AiAlwaysAcceptCard },
    { 0x1261, Ov002_AiAlwaysAcceptCard },
    { DARK_MAGIC_RITUAL, Ov002_AiAlwaysAcceptCard },
    { BLACK_ILLUSION_RITUAL, Ov002_AiUsesBlackIllusionRitual },
    { CURSE_OF_THE_MASKED_BEAST, Ov002_AiAlwaysAcceptCard },
    { 0x1438, Ov002_AiAlwaysAcceptCard },
    { 0x1442, Ov002_AiAlwaysAcceptCard },
    { 0x15e1, Ov002_AiAlwaysAcceptCard },
    { SHINATOS_ARK, Ov002_AiAlwaysAcceptCard },
    { 0x1697, Ov002_AiAlwaysAcceptCard },
    { 0x1699, Ov002_AiAlwaysAcceptCard },
    { DORIADOS_BLESSING, Ov002_AiAlwaysAcceptCard },
    { 0x18cf, Ov002_AiAlwaysAcceptCard },
    { CONTRACT_WITH_THE_ABYSS, Ov002_AiAlwaysAcceptCard },
    { EARTH_CHANT, Ov002_AiAlwaysAcceptCard },
    { END_OF_THE_WORLD, Ov002_AiAlwaysAcceptCard },
    { MEGAMORPH, Ov002_AiUsesMegamorph },
    { LEGENDARY_SWORD, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SWORD_OF_DARK_DESTRUCTION, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { DARK_ENERGY, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { AXE_OF_DESPAIR, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { LASER_CANNON_ARMOR, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { INSECT_ARMOR_WITH_LASER_CANNON, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { ELFS_LIGHT, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BEAST_FANGS, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { STEEL_SHELL, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { VILE_GERMS, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BLACK_PENDANT, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SILVER_BOW_AND_ARROW, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { HORN_OF_LIGHT, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { HORN_OF_THE_UNICORN, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { DRAGON_TREASURE, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { ELECTRO_WHIP, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { CYBER_SHIELD, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { MYSTICAL_MOON, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { MALEVOLENT_NUZZLER, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { VIOLET_CRYSTAL, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BOOK_OF_SECRET_ARTS, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { INVIGORATION, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { MACHINE_CONVERSION_FACTORY, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { RAISE_BODY_HEAT, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { FOLLOW_WIND, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { POWER_OF_KAISHIN, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SALAMANDRA, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { METALMORPH, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BRIGHT_CASTLE, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { CARD_7_COMPLETED, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BURNING_SPEAR, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { GUST_FAN, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SWORD_OF_DEEP_SEATED, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { STIM_PACK, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SWORD_OF_DRAGONS_SOUL, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { MASK_OF_BRUTALITY, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { LIGHTNING_BLADE, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { UNITED_WE_STAND, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { MAGE_POWER, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { DARK_MAGICIAN_S_TOME_OF_BLACK_MAGIC, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { CYCLON_LASER, Ov002_AiAcceptsEquipOnStrongMonster },
    { DRAGONIC_ATTACK, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BIG_BANG_SHOT, Ov002_AiAcceptsEquipOnStrongMonster },
    { BUTTERFLY_DAGGER_ELMA, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SHOOTING_STAR_BOW_CEAL, Ov002_AiAcceptsEquipOnStrongMonster },
    { GRAVITY_AXE_GRARL, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { WICKED_BREAKING_FLAMBERGE_BAOU, Ov002_AiAcceptsEquipOnStrongMonster },
    { FUSION_WEAPON, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { RITUAL_WEAPON, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { SCROLL_OF_BEWITCHMENT, Ov002_AiAcceptsEquipOnStrongMonster },
    { CESTUS_OF_DAGLA, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { FUSION_SWORD_MURASAME_BLADE, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { DIVINE_SWORD_PHOENIX_BLADE, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { MISTOBODY, Ov002_AiAcceptsEquipOnStrongMonster },
    { ARMED_CHANGER, Ov002_AiAcceptsEquipOnStrongMonster },
    { HEART_OF_CLEAR_WATER, Ov002_AiUsesHeartOfClearWater },
    { BLAST_WITH_CHAIN, Ov002_AiUsesBlastWithChain },
    { OPTI_CAMOUFLAGE_ARMOR, Ov002_AiAcceptsEquipOnStrongMonster },
    { ROD_OF_SILENCE_KAY_EST, Ov002_AiAcceptsEquipOnStrongMonster },
    { ANCIENT_GEAR_TANK, Ov002_AiHasEquipTargetWithAtLeast1300Attack },
    { BUSTER_RANCHER, Ov002_AiUsesBusterRancher },
    { BIG_EVOLUTION_PILL, Ov002_AiUsesBigEvolutionPill },
    { RIRYOKU, Ov002_AiUsesRiryoku },
    { REVERSE_TRAP, Ov002_AiUsesReverseTrap },
    { CURSE_OF_ANUBIS, Ov002_AiUsesCurseOfAnubis },
    { BLOCK_ATTACK, Ov002_AiCanBeatAttackerInDefense },
    { 0x1913, Ov002_AiCanBeatAttackerInDefense },
    { STOP_DEFENSE, Ov002_AiUsesStopDefense },
    { ENEMY_CONTROLLER, Ov002_AiCanBeatMonsterAfterPositionChange },
    { SPARK_BLASTER, Ov002_AiCanBeatMonsterAfterPositionChange },
    { SHIELD_SWORD, Ov002_AiUsesShieldSword },
    { CARD_DESTRUCTION, Ov002_AiUsesCardDestruction },
    { EXCHANGE, Ov002_AiUsesExchange },
    { SPIRITUALISM, Ov002_AiAlwaysAcceptCard },
    { FINAL_DESTINY, Ov002_AiUsesFinalDestiny },
    { BIG_WAVE_SMALL_WAVE, Ov002_AiUsesBigWaveSmallWave },
    { BECKONING_LIGHT, Ov002_AiUsesBeckoningLight },
    { MAGICAL_MALLET, Ov002_AiUsesMagicalMallet },
    { RELOAD, Ov002_AiShouldReplaceHand },
    { DRAGGED_DOWN_INTO_THE_GRAVE, Ov002_AiShouldReplaceHand },
    { A_FEATHER_OF_THE_PHOENIX, Ov002_AiShouldRecoverPriorityCard },
    { SPELL_REPRODUCTION, Ov002_AiShouldRecoverPriorityCard },
    { 0x1436, Ov002_AiAlwaysAcceptCard },
    { CARD_OF_SANCTITY, Ov002_AiAlwaysAcceptCard },
    { POT_OF_GENEROSITY, Ov002_AiAlwaysAcceptCard },
    { GOOD_GOBLIN_HOUSEKEEPING, Ov002_AiAlwaysAcceptCard },
};
