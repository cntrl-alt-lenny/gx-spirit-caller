/* gOv002_AiOpeningPlayRules: the computer's tests before it uses a card in its own turn
 * (Ov002_AiRunOpeningPlays). */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_prediction.h"

extern CardFunction Ov002_AiShouldUseBurnCard;
extern CardFunction Ov002_AiUsesColdWave;
extern CardFunction Ov002_AiUsesTremendousFire;
extern CardFunction Ov002_AiUsesHarpiesFeatherDuster;
extern CardFunction Ov002_AiHasPriorityOpposingBackRow;
extern CardFunction Ov002_AiUsesGiantTrunade;
extern CardFunction Ov002_AiShouldClearBackRows;
extern CardFunction Ov002_AiUsesSoulRelease;
extern CardFunction Ov002_AiUsesWindstormOfEtaqua;
extern CardFunction Ov002_AiUsesToonWorld;
extern CardFunction Ov002_AiUsesCostDown;
extern CardFunction Ov002_AiUsesLevelConversionLab;
extern CardFunction Ov002_AiUsesMetalmorph;
extern CardFunction Ov002_AiUsesThunderDragon;
extern CardFunction Ov002_AiUsesKingOfTheSwamp;

const CardFunctionEntry gOv002_AiOpeningPlayRules[67] = {
    { COLD_WAVE, Ov002_AiUsesColdWave },
    { HARPIES_FEATHER_DUSTER, Ov002_AiUsesHarpiesFeatherDuster },
    { HEAVY_STORM, Ov002_AiShouldClearBackRows },
    { A_WINGBEAT_OF_GIANT_DRAGON, Ov002_AiShouldClearBackRows },
    { SPELL_ABSORPTION, Ov002_AiAcceptsFieldDuplicate },
    { SPELL_ECONOMICS, Ov002_AiAcceptsFieldDuplicate },
    { CHAOS_END, Ov002_AiShouldClearBothMonsterRows },
    { DARK_HOLE, Ov002_AiShouldClearBothMonsterRows },
    { DE_SPELL, Ov002_AiHasFittingOpposingSlot },
    { REMOVE_TRAP, Ov002_AiHasFittingOpposingSlot },
    { BAIT_DOLL, Ov002_AiHasFittingOpposingSlot },
    { MYSTICAL_SPACE_TYPHOON, Ov002_AiHasPriorityOpposingBackRow },
    { DUST_TORNADO, Ov002_AiHasPriorityOpposingBackRow },
    { GIANT_TRUNADE, Ov002_AiUsesGiantTrunade },
    { NOBLEMAN_OF_CROSSOUT, Ov002_AiHasFittingOpposingSlot },
    { NOBLEMAN_OF_EXTERMINATION, Ov002_AiHasFittingOpposingSlot },
    { MOOYAN_CURRY, Ov002_AiShouldGainLife },
    { RED_MEDICINE, Ov002_AiShouldGainLife },
    { GOBLIN_S_SECRET_REMEDY, Ov002_AiShouldGainLife },
    { SOUL_OF_THE_PURE, Ov002_AiShouldGainLife },
    { DIAN_KETO_THE_CURE_MASTER, Ov002_AiShouldGainLife },
    { BLUE_MEDICINE, Ov002_AiShouldGainLife },
    { GOBLIN_THIEF, Ov002_AiShouldGainLife },
    { RAIN_OF_MERCY, Ov002_AiShouldGainLife },
    { POISON_OF_THE_OLD_MAN, Ov002_AiShouldGainLife },
    { DARK_ROOM_OF_NIGHTMARE, Ov002_AiAcceptsFieldDuplicate },
    { METEOR_OF_DESTRUCTION, Ov002_AiAlwaysAcceptCard },
    { TREMENDOUS_FIRE, Ov002_AiUsesTremendousFire },
    { OOKAZI, Ov002_AiShouldUseBurnCard },
    { FINAL_FLAME, Ov002_AiShouldUseBurnCard },
    { SPARKS, Ov002_AiShouldUseBurnCard },
    { HINOTAMA, Ov002_AiShouldUseBurnCard },
    { RAIMEI, Ov002_AiShouldUseBurnCard },
    { RESTRUCTER_REVOLUTION, Ov002_AiShouldUseBurnCard },
    { METEOR_OF_DESTRUCTION, Ov002_AiShouldUseBurnCard },
    { D_D_DYNAMITE, Ov002_AiShouldUseBurnCard },
    { CONFISCATION, Ov002_AiAlwaysAcceptCard },
    { DELINQUENT_DUO, Ov002_AiAlwaysAcceptCard },
    { THE_FORCEFUL_SENTRY, Ov002_AiAlwaysAcceptCard },
    { LIGHTFORCE_SWORD, Ov002_AiAlwaysAcceptCard },
    { REASONING, Ov002_AiAlwaysAcceptCard },
    { MIRACLE_DIG, Ov002_AiAlwaysAcceptCard },
    { ENCHANTING_FITTING_ROOM, Ov002_AiAlwaysAcceptCard },
    { RED_EYES_B_CHICK, Ov002_AiAlwaysAcceptCard },
    { THUNDER_DRAGON, Ov002_AiUsesThunderDragon },
    { KING_OF_THE_SWAMP, Ov002_AiUsesKingOfTheSwamp },
    { PAINFUL_CHOICE, Ov002_AiAlwaysAcceptCard },
    { SOUL_RELEASE, Ov002_AiUsesSoulRelease },
    { WINDSTORM_OF_ETAQUA, Ov002_AiUsesWindstormOfEtaqua },
    { COST_DOWN, Ov002_AiUsesCostDown },
    { LEVEL_CONVERSION_LAB, Ov002_AiUsesLevelConversionLab },
    { TOON_WORLD, Ov002_AiUsesToonWorld },
    { TERRAFORMING, Ov002_AiHasListableCards },
    { 0x1534, Ov002_AiHasListableCards },
    { MAUSOLEUM_OF_THE_EMPEROR, Ov002_AiShouldActivateFieldEffect },
    { METALMORPH, Ov002_AiUsesMetalmorph },
    { BANNER_OF_COURAGE, Ov002_AiAcceptsFieldDuplicate },
    { KISHIDO_SPIRIT, Ov002_AiAcceptsFieldDuplicate },
    { POISON_FANGS, Ov002_AiAcceptsFieldDuplicate },
    { SECOND_COIN_TOSS, Ov002_AiAcceptsFieldDuplicate },
    { CARD_OF_SAFE_RETURN, Ov002_AiAcceptsFieldDuplicate },
    { CATHEDRAL_OF_NOBLES, Ov002_AiUsesCathedralOfNobles },
    { THE_A_FORCES, Ov002_AiAcceptsFieldDuplicate },
    { SOUL_ABSORPTION, Ov002_AiAcceptsFieldDuplicate },
    { DIMENSIONAL_FISSURE, Ov002_AiAcceptsFieldDuplicate },
    { 0x1444, Ov002_AiAcceptsFieldDuplicate },
    { SAMSARA, Ov002_AiAcceptsFieldDuplicate },
};
