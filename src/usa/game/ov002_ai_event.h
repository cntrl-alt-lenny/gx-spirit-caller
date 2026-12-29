#ifndef GAME_OV002_AI_EVENT_H_
#define GAME_OV002_AI_EVENT_H_

#include "ov002_ai.h"

#include "ov002_event_detail.h"

typedef Ov002EventDetail Ov002AiEventDetail;

/* Kuriboh and Sebek's Blessing use the low half of the event value. */
typedef struct {
    u16 id;
    u16 player : 1;
    u16 : 15;
    char pad4[0x10];
    u32 amount : 16;
    u32 : 16;
} Ov002AmountEffect;

int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect);
int Ov002_AiCanAffordChainEnergy(int player);
int Ov002_AiChooseChainReply(int player, Ov002Effect *link);
int Ov002_AiChooseEventReply(int player, Ov002Effect *previous);
int Ov002_AiHasFittingOpposingSlot(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiHasNoOwnSummonEvent(Ov002Effect *effect);
int Ov002_AiIsFirstTargetOrBroadThreat(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect);
int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slotIndex);
int Ov002_AiRepliesToOpposingCard(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiRepliesWithSolemnJudgment(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiShouldCounterOpposingThreat(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiShouldEquipOpposingMonster(Ov002Effect *effect);
int Ov002_AiTryMonsterReply(int player);
int Ov002_AiTryReplyCard(int side, const Ov002AiRule *rule, Ov002Effect *previous);

#endif /* GAME_OV002_AI_EVENT_H_ */
