/* Check costs and apply changes to life points. */
#ifndef GAME_OV002_COSTS_H_
#define GAME_OV002_COSTS_H_

#include "ov002_effect.h"

void Ov002_ChangeLifePoints(int gain);
void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);
int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
void Ov002_DiscardHandCardAsCost(int player, int handIndex);
int Ov002_FilterManticoreOfDarknessCost(int player, int area, int index);
int Ov002_GetDiscardCostCount(Ov002Effect *effect);
int Ov002_GetDiscardSides(Ov002Effect *effect);
int Ov002_GetEffectDamageSides(Ov002Effect *effect);
int Ov002_GetEffectDrawCount(Ov002Effect *self);
int Ov002_GetEffectDrawSides(int id);
int Ov002_GetHandSendCostCount(Ov002Effect *effect);
int Ov002_GetLifePointCost(Ov002Effect *effect);
int Ov002_GetSpellCounterCost(Ov002Effect *effect);
int Ov002_HasDiscardCostCards(
        int player, int count, int excludedCopy, int monstersOnly, int spellsOnly);
int Ov002_HasHandCostByCategory(int player, int remaining, int excluded, int kind);
int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
int Ov002_PassesCardBanAndLifePointChecks(int player, int cardId);
void Ov002_PayChainEnergyCost(int player);
int Ov002_PayElementalHeroNeoBubblemanCost(void);
int Ov002_PayMonsterAttackCost(int player);
int Ov002_PaySpecialSummonLifePointCost(void);
int Ov002_PaySpellAttackCosts(int player);
int Ov002_PaySummonCostCard6476(void);
int Ov002_PayTheTrickyCost(void);
int Ov002_PayVampireGenesisCost(void);
void Ov002_SendHandCardAsCost(int player, int handIndex);

#endif /* GAME_OV002_COSTS_H_ */
