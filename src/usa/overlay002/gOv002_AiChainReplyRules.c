/* gOv002_AiChainReplyRules: the computer's tests before it answers with a card in a chain
 * (Ov002_AiChooseChainReply). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiRepliesWithGraverobber;
extern CardFunction Ov002_AiRepliesWithDisappear;
extern CardFunction Ov002_AiRepliesToOpposingLink;
extern CardFunction Ov002_AiRepliesWithNonFusionArea;
extern CardFunction Ov002_AiRepliesToOpposingCard;
extern CardFunction Ov002_AiShouldCounterOpposingThreat;
extern CardFunction Ov002_AiRepliesWithTheDragonsBead;
extern CardFunction Ov002_AiRepliesWithImperialOrder;
extern CardFunction Ov002_AiRepliesWithRoyalDecree;
extern CardFunction Ov002_AiRepliesWithSolemnJudgment;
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
extern CardFunction Ov002_AiIsFirstTargetOrBroadThreat;
extern CardFunction Ov002_AiShouldRemoveOpposingBackRow;
extern CardFunction Ov002_AiCanRespondWithOwnTarget;
extern CardFunction Ov002_AiRepliesWithSnakeFang;
extern CardFunction Ov002_AiRepliesWithTheFluteOfSummoningKuriboh;
extern CardFunction Ov002_AiHasOwnControlledMonsterTarget;
extern CardFunction Ov002_AiCanUseTargetedMonsterForReply;
extern CardFunction Ov002_AiRepliesWithDivineWrath;
extern CardFunction Ov002_AiWouldLinkLowerOwnLife;
extern CardFunction Ov002_AiAlwaysAcceptCard;

const CardFunctionEntry gOv002_AiChainReplyRules[93] = {
    { 0x17c2, Ov002_AiRepliesToOpposingLink },
    { 0x17d4, Ov002_AiRepliesToOpposingLink },
    { 0x17c6, Ov002_AiRepliesToOpposingLink },
    { 0x12f5, Ov002_AiAlwaysAcceptCard },
    { 0x12f7, Ov002_AiAlwaysAcceptCard },
    { 0x12f6, Ov002_AiAlwaysAcceptCard },
    { 0x131c, Ov002_AiAlwaysAcceptCard },
    { 0x1258, Ov002_AiAlwaysAcceptCard },
    { 0x16db, Ov002_AiAlwaysAcceptCard },
    { 0x158a, Ov002_AiAlwaysAcceptCard },
    { 0x1774, Ov002_AiAlwaysAcceptCard },
    { 0x197a, Ov002_AiRepliesWithNonFusionArea },
    { 0x14b6, Ov002_AiRepliesToOpposingLink },
    { 0x14c7, Ov002_AiRepliesToOpposingLink },
    { 0x132d, Ov002_AiShouldRemoveOpposingBackRow },
    { 0x137c, Ov002_AiShouldRemoveOpposingBackRow },
    { 0x1379, Ov002_AiRepliesWithGraverobber },
    { 0x1515, Ov002_AiRepliesWithDisappear },
    { 0x162a, Ov002_AiRepliesToOpposingCard },
    { 0x1960, Ov002_AiRepliesToOpposingCard },
    { 0x148f, Ov002_AiRepliesToOpposingCard },
    { 0x153e, Ov002_AiRepliesToOpposingCard },
    { 0x1721, Ov002_AiRepliesToOpposingCard },
    { 0x176b, Ov002_AiRepliesToOpposingCard },
    { 0x18dd, Ov002_AiRepliesToOpposingCard },
    { 0x18de, Ov002_AiRepliesToOpposingCard },
    { 0x134f, Ov002_AiRepliesToOpposingCard },
    { 0x1541, Ov002_AiRepliesToOpposingCard },
    { 0x15a7, Ov002_AiAlwaysAcceptCard },
    { 0x156e, Ov002_AiAlwaysAcceptCard },
    { 0x15ab, Ov002_AiRepliesToOpposingCard },
    { 0x198f, Ov002_AiRepliesToOpposingCard },
    { 0x1360, Ov002_AiRepliesWithImperialOrder },
    { 0x1302, Ov002_AiRepliesWithRoyalDecree },
    { 0x148c, Ov002_AiRepliesToOpposingCard },
    { 0x183a, Ov002_AiRepliesToOpposingCard },
    { 0x1470, Ov002_AiRepliesToOpposingCard },
    { 0x15fc, Ov002_AiShouldCounterOpposingThreat },
    { 0x1936, Ov002_AiShouldCounterOpposingThreat },
    { 0x140d, Ov002_AiRepliesToOpposingCard },
    { 0x12fe, Ov002_AiShouldCounterOpposingThreat },
    { 0x12ff, Ov002_AiShouldCounterOpposingThreat },
    { 0x16a6, Ov002_AiRepliesToOpposingCard },
    { 0x16dd, Ov002_AiRepliesToOpposingCard },
    { 0x15f1, Ov002_AiShouldCounterOpposingThreat },
    { 0x14de, Ov002_AiRepliesWithTheDragonsBead },
    { 0x1a24, Ov002_AiShouldCounterOpposingThreat },
    { 0x1a25, Ov002_AiShouldCounterOpposingThreat },
    { 0x162b, Ov002_AiShouldCounterOpposingThreat },
    { 0x1849, Ov002_AiRepliesWithDivineWrath },
    { 0x12fd, Ov002_AiRepliesWithSolemnJudgment },
    { 0x19e1, Ov002_AiShouldCounterOutsideAttackEvents },
    { 0x19e2, Ov002_AiShouldCounterOutsideAttackEvents },
    { 0x1975, Ov002_AiRepliesWithDarkDeal },
    { 0x1327, Ov002_AiCanRedirectFromOwnSide },
    { 0x1719, Ov002_AiCanRedirectFromOwnSide },
    { 0x1517, Ov002_AiRepliesToOpposingCard },
    { 0x1b24, Ov002_AiRepliesToOpposingCard },
    { 0x14b3, Ov002_AiRepliesToOpposingCard },
    { 0x1928, Ov002_AiFitsFirstOpposingLinkTarget },
    { 0x192a, Ov002_AiFitsFirstOpposingLinkTarget },
    { 0x143f, Ov002_AiRepliesWithCard5183 },
    { 0x184b, Ov002_AiRepliesWithRareMetalmorph },
    { 0x14d3, Ov002_AiCanEvadeTargetBySetting },
    { 0x1538, Ov002_AiCanEvadeTargetBySetting },
    { 0x1850, Ov002_AiWouldLinkLowerOwnLife },
    { 0x1805, Ov002_AiWouldLinkLowerOwnLife },
    { 0x14e6, Ov002_AiRepliesWithEmergencyProvisions },
    { 0x166a, Ov002_AiRepliesWithOjamaTrio },
    { 0x19b7, Ov002_AiAlwaysAcceptCard },
    { 0x183e, Ov002_AiRepliesWithSerialSpell },
    { 0x16a5, Ov002_AiRepliesWithDiceReRoll },
    { 0x15f7, Ov002_AiRepliesWithFormationUnion },
    { 0x12f1, Ov002_AiCanRespondWithOwnTarget },
    { 0x12f2, Ov002_AiCanRespondWithOwnTarget },
    { 0x1329, Ov002_AiCanRespondWithOwnTarget },
    { 0x132a, Ov002_AiCanRespondWithOwnTarget },
    { 0x1330, Ov002_AiRepliesWithSnakeFang },
    { 0x12cf, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x12d0, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x145a, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x1548, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x1776, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x1378, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x12d2, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x1316, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x195f, Ov002_AiIsFirstTargetOrBroadThreat },
    { 0x19ec, Ov002_AiRepliesWithTheFluteOfSummoningKuriboh },
    { 0x15b8, Ov002_AiHasOwnControlledMonsterTarget },
    { 0x175a, Ov002_AiHasOwnControlledMonsterTarget },
    { 0x1a98, Ov002_AiCanUseTargetedMonsterForReply },
    { 0x1a9a, Ov002_AiCanUseTargetedMonsterForReply },
    { 0x1768, Ov002_AiCanUseTargetedMonsterForReply },
};
