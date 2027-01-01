/* gOv002_AiChainReplyRules: the computer's tests before it answers with a card in a chain
 * (Ov002_AiChooseChainReply). */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai_event.h"

extern CardFunction Ov002_AiRepliesWithGraverobber;
extern CardFunction Ov002_AiRepliesWithDisappear;
extern CardFunction Ov002_AiRepliesToOpposingLink;
extern CardFunction Ov002_AiRepliesWithNonFusionArea;
extern CardFunction Ov002_AiRepliesWithTheDragonsBead;
extern CardFunction Ov002_AiRepliesWithImperialOrder;
extern CardFunction Ov002_AiRepliesWithRoyalDecree;
extern CardFunction Ov002_AiShouldCounterOutsideAttackEvents;
extern CardFunction Ov002_AiFitsFirstOpposingLinkTarget;
extern CardFunction Ov002_AiRepliesWithCard5183;
extern CardFunction Ov002_AiRepliesWithDarkDeal;
extern CardFunction Ov002_AiCanRedirectFromOwnSide;
extern CardFunction Ov002_AiRepliesWithRareMetalmorph;
extern CardFunction Ov002_AiRepliesWithEmergencyProvisions;
extern CardFunction Ov002_AiCanEvadeTargetBySetting;
extern CardFunction Ov002_AiRepliesWithFormationUnion;
extern CardFunction Ov002_AiRepliesWithOjamaTrio;
extern CardFunction Ov002_AiRepliesWithSerialSpell;
extern CardFunction Ov002_AiRepliesWithDiceReRoll;
extern CardFunction Ov002_AiShouldRemoveOpposingBackRow;
extern CardFunction Ov002_AiCanRespondWithOwnTarget;
extern CardFunction Ov002_AiRepliesWithSnakeFang;
extern CardFunction Ov002_AiRepliesWithTheFluteOfSummoningKuriboh;
extern CardFunction Ov002_AiHasOwnControlledMonsterTarget;
extern CardFunction Ov002_AiCanUseTargetedMonsterForReply;
extern CardFunction Ov002_AiRepliesWithDivineWrath;
extern CardFunction Ov002_AiWouldLinkLowerOwnLife;

const CardFunctionEntry gOv002_AiChainReplyRules[93] = {
    { BLUE_EYES_SHINING_DRAGON, Ov002_AiRepliesToOpposingLink },
    { HORUS_THE_BLACK_FLAME_DRAGON_LV8, Ov002_AiRepliesToOpposingLink },
    { 0x17c6, Ov002_AiRepliesToOpposingLink },
    { 0x12f5, Ov002_AiAlwaysAcceptCard },
    { 0x12f7, Ov002_AiAlwaysAcceptCard },
    { 0x12f6, Ov002_AiAlwaysAcceptCard },
    { 0x131c, Ov002_AiAlwaysAcceptCard },
    { 0x1258, Ov002_AiAlwaysAcceptCard },
    { BIG_BURN, Ov002_AiAlwaysAcceptCard },
    { 0x158a, Ov002_AiAlwaysAcceptCard },
    { 0x1774, Ov002_AiAlwaysAcceptCard },
    { NON_FUSION_AREA, Ov002_AiRepliesWithNonFusionArea },
    { 0x14b6, Ov002_AiRepliesToOpposingLink },
    { 0x14c7, Ov002_AiRepliesToOpposingLink },
    { MYSTICAL_SPACE_TYPHOON, Ov002_AiShouldRemoveOpposingBackRow },
    { DUST_TORNADO, Ov002_AiShouldRemoveOpposingBackRow },
    { GRAVEROBBER, Ov002_AiRepliesWithGraverobber },
    { DISAPPEAR, Ov002_AiRepliesWithDisappear },
    { JAR_ROBBER, Ov002_AiRepliesToOpposingCard },
    { FEATHER_WIND, Ov002_AiRepliesToOpposingCard },
    { RIRYOKU_FIELD, Ov002_AiRepliesToOpposingCard },
    { TUTAN_MASK, Ov002_AiRepliesToOpposingCard },
    { TRAP_JAMMER, Ov002_AiRepliesToOpposingCard },
    { ARMOR_BREAK, Ov002_AiRepliesToOpposingCard },
    { SPELL_STOPPING_STATUTE, Ov002_AiRepliesToOpposingCard },
    { ROYAL_SURRENDER, Ov002_AiRepliesToOpposingCard },
    { WORLD_SUPPRESSION, Ov002_AiRepliesToOpposingCard },
    { CURSE_OF_ROYAL, Ov002_AiRepliesToOpposingCard },
    { BARREL_BEHIND_THE_DOOR, Ov002_AiAlwaysAcceptCard },
    { SPELL_OF_PAIN, Ov002_AiAlwaysAcceptCard },
    { TRAP_OF_BOARD_ERASER, Ov002_AiRepliesToOpposingCard },
    { RING_OF_DEFENSE, Ov002_AiRepliesToOpposingCard },
    { IMPERIAL_ORDER, Ov002_AiRepliesWithImperialOrder },
    { ROYAL_DECREE, Ov002_AiRepliesWithRoyalDecree },
    { 0x148c, Ov002_AiRepliesToOpposingCard },
    { 0x183a, Ov002_AiRepliesToOpposingCard },
    { JUDGMENT_OF_ANUBIS, Ov002_AiRepliesToOpposingCard },
    { DARK_PALADIN, Ov002_AiShouldCounterOpposingThreat },
    { 0x1936, Ov002_AiShouldCounterOpposingThreat },
    { MAGIC_DRAIN, Ov002_AiRepliesToOpposingCard },
    { MAGIC_JAMMER, Ov002_AiShouldCounterOpposingThreat },
    { SEVEN_TOOLS_OF_THE_BANDIT, Ov002_AiShouldCounterOpposingThreat },
    { SPELL_VANISHING, Ov002_AiRepliesToOpposingCard },
    { CURSED_SEAL_OF_THE_FORBIDDEN_SPELL, Ov002_AiRepliesToOpposingCard },
    { SPELL_SHIELD_TYPE_8, Ov002_AiShouldCounterOpposingThreat },
    { THE_DRAGONS_BEAD, Ov002_AiRepliesWithTheDragonsBead },
    { 0x1a24, Ov002_AiShouldCounterOpposingThreat },
    { 0x1a25, Ov002_AiShouldCounterOpposingThreat },
    { MY_BODY_AS_A_SHIELD, Ov002_AiShouldCounterOpposingThreat },
    { DIVINE_WRATH, Ov002_AiRepliesWithDivineWrath },
    { SOLEMN_JUDGMENT, Ov002_AiRepliesWithSolemnJudgment },
    { GOBLIN_OUT_OF_THE_FRYING_PAN, Ov002_AiShouldCounterOutsideAttackEvents },
    { MALFUNCTION, Ov002_AiShouldCounterOutsideAttackEvents },
    { DARK_DEAL, Ov002_AiRepliesWithDarkDeal },
    { FAIRYS_HAND_MIRROR, Ov002_AiCanRedirectFromOwnSide },
    { FIENDS_HAND_MIRROR, Ov002_AiCanRedirectFromOwnSide },
    { ROYAL_OPPRESSION, Ov002_AiRepliesToOpposingCard },
    { FUSION_GUARD, Ov002_AiRepliesToOpposingCard },
    { DRAMATIC_RESCUE, Ov002_AiRepliesToOpposingCard },
    { SPIRITUAL_WATER_ART_AOI, Ov002_AiFitsFirstOpposingLinkTarget },
    { SPIRITUAL_WIND_ART_MIYABI, Ov002_AiFitsFirstOpposingLinkTarget },
    { 0x143f, Ov002_AiRepliesWithCard5183 },
    { RARE_METALMORPH, Ov002_AiRepliesWithRareMetalmorph },
    { READY_FOR_INTERCEPTING, Ov002_AiCanEvadeTargetBySetting },
    { BOOK_OF_MOON, Ov002_AiCanEvadeTargetBySetting },
    { PIKERU_S_CIRCLE_OF_ENCHANTMENT, Ov002_AiWouldLinkLowerOwnLife },
    { HALLOWED_LIFE_BARRIER, Ov002_AiWouldLinkLowerOwnLife },
    { EMERGENCY_PROVISIONS, Ov002_AiRepliesWithEmergencyProvisions },
    { OJAMA_TRIO, Ov002_AiRepliesWithOjamaTrio },
    { TREASURE_MAP, Ov002_AiAlwaysAcceptCard },
    { SERIAL_SPELL, Ov002_AiRepliesWithSerialSpell },
    { DICE_RE_ROLL, Ov002_AiRepliesWithDiceReRoll },
    { FORMATION_UNION, Ov002_AiRepliesWithFormationUnion },
    { REINFORCEMENTS, Ov002_AiCanRespondWithOwnTarget },
    { CASTLE_WALLS, Ov002_AiCanRespondWithOwnTarget },
    { RUSH_RECKLESSLY, Ov002_AiCanRespondWithOwnTarget },
    { THE_RELIABLE_GUARDIAN, Ov002_AiCanRespondWithOwnTarget },
    { SNAKE_FANG, Ov002_AiRepliesWithSnakeFang },
    { GRACEFUL_DICE, Ov002_AiIsFirstTargetOrBroadThreat },
    { SKULL_DICE, Ov002_AiIsFirstTargetOrBroadThreat },
    { JAR_OF_GREED, Ov002_AiIsFirstTargetOrBroadThreat },
    { RECKLESS_GREED, Ov002_AiIsFirstTargetOrBroadThreat },
    { CORPSE_OF_YATA_GARASU, Ov002_AiIsFirstTargetOrBroadThreat },
    { TIME_SEAL, Ov002_AiIsFirstTargetOrBroadThreat },
    { SCAPEGOAT, Ov002_AiIsFirstTargetOrBroadThreat },
    { WABOKU, Ov002_AiIsFirstTargetOrBroadThreat },
    { HERO_BARRIER, Ov002_AiIsFirstTargetOrBroadThreat },
    { THE_FLUTE_OF_SUMMONING_KURIBOH, Ov002_AiRepliesWithTheFluteOfSummoningKuriboh },
    { INTERDIMENSIONAL_MATTER_TRANSPORTER, Ov002_AiHasOwnControlledMonsterTarget },
    { MYSTIK_WOK, Ov002_AiHasOwnControlledMonsterTarget },
    { 0x1a98, Ov002_AiCanUseTargetedMonsterForReply },
    { 0x1a9a, Ov002_AiCanUseTargetedMonsterForReply },
    { NINJITSU_ART_OF_TRANSFORMATION, Ov002_AiCanUseTargetedMonsterForReply },
};
