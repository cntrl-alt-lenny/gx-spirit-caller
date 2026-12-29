/* Ask a player for a choice and read the reply. */
#ifndef GAME_OV002_REQUEST_H_
#define GAME_OV002_REQUEST_H_

#include "game/types.h"

void Ov002_ActivatePlayerRequest(void);
int Ov002_CompleteRequest16(int unusedPlayer);
u16 Ov002_GetSecondReplyValue(void);
int Ov002_IsWaitingForPlayer(int player);
void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes);
void Ov002_RequestCardListChoice(int player, int effectId, int value);
void Ov002_RequestCardPrompt(int player, int effectId);
void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
void Ov002_RequestChangeControl(int player, int slot);
void Ov002_RequestChoiceFromSuppliedCards(int player, int effectId, const u16 *cards, int count);
void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
void Ov002_RequestChooseHandCard(int player, int effectId);
void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
void Ov002_RequestDDDesignatorHandChoice(int player, int effectId, int declaredId);
void Ov002_RequestDamageStep(u32 markAttackUsed);
void Ov002_RequestDieRoll(int player, int slot);
void Ov002_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);
void Ov002_RequestDiscardCostByCategory(int player, int count, int category);
void Ov002_RequestGraveCardChoice(int player, int effectId, int filter);
void Ov002_RequestHandLimitDiscard(int player, u32 excess);
void Ov002_RequestMagicDrainDiscard(int player, int count, int category, int opposingEffect);
void Ov002_RequestMercilessCrossoutHandSend(int player, int opposingEffect, int count);
void Ov002_RequestMonsterType(int player, int effectId);
void Ov002_RequestMultipleDiceRolls(int player, int slot, int count);
void Ov002_RequestNumber(int player, int effectId, int amount);
void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
void Ov002_RequestRandomHandIndexOrRemoval(int player, int removeCount);
void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);
void Ov002_RequestSendHandToGrave(int player, int count, int monstersOnly, int spellsOnly);
void Ov002_RequestShowOtherDeck(int player);
void Ov002_RequestShowSelection(int player, int effectId, int selection);
void Ov002_RequestTributeChoice(int player, u16 excludedLocation, int options);
void Ov002_RequestTyrantDragonTribute(int player, u16 excludedLocation, int type, int count);
void Ov002_RequestVanitysCallNegation(int player, int linkCount);
void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);
void Ov002_StartPlayerRequestWithValues(int player, int kind, void *values, int count);

#endif /* GAME_OV002_REQUEST_H_ */
