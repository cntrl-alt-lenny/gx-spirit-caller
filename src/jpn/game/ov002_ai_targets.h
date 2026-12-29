/* Choose cards, slots and tributes for the computer player. */
#ifndef GAME_OV002_AI_TARGETS_H_
#define GAME_OV002_AI_TARGETS_H_

#include "game/ov002_ai_filter.h"
#include "ov002_effect.h"

int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy);
void Ov002_AiChooseHandSummonOrSet(int player);
int Ov002_AiChooseListCards(int player, int effectId, int filter, int limit);
int Ov002_AiChooseListCardsWithAdjustedLimit(int player, int effectId, int filter, int requested);
int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
int Ov002_AiCountEnabledMonstersByTest(int player, int (*test)(int));
int Ov002_AiCountInfernoRecklessSummonChoices(int player, int slotIndex);
int Ov002_AiCountMachineDuplicationChoices(int player, int slotIndex);
int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);
int Ov002_AiCountPrioritySpellsAndTraps(int player);
int Ov002_AiFindExchangeCard(int opponentPlayer);
int Ov002_AiFindFallbackTribute(int player, int forSummon);
int Ov002_AiFindLevelUpCard(int player, int slotIndex);
int Ov002_AiFindMissingCardWithLimitBelowTwo(int player);
int Ov002_AiFindMissingPriorityOrLimitedCard(int player);
int Ov002_AiFindPreferredTribute(int player, int forSummon);
int Ov002_AiFindUnselectedCardById(int cardId);
int Ov002_AiFindUnselectedCardByOwnerAndId(u32 owner, u32 cardId);
int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode);
int Ov002_AiGetTargetMask(Ov002AiFilter filter);
int Ov002_AiGetTributeCount(int player, int copy, int checkSet);
unsigned int Ov002_AiGetTributeMask(int player, int forSummon);
int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);
int Ov002_AiHasCardInHandOrField(int player, int cardId);
int Ov002_AiHasDiscardCandidate(int player);
int Ov002_AiIsGraveBenefitCard(int id);
int Ov002_AiIsListCardSelected(int index);
int Ov002_AiIsPriorityCard(int id, int excludeConditional);
int Ov002_AiPickBackRowTarget(int player, u32 mask);
int Ov002_AiPickDiscard(int player, Ov002AiFilter filter, int flag, int excludeFallback);
int Ov002_AiPickElementalHeroPartner(int player);
int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
int Ov002_AiPickExpendableSlot(int player, u32 mask, int limitTo1400);
int Ov002_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask);
int Ov002_AiPickFittingMonsterExcept(
        Ov002Effect *effect, int player, int attackOrder, int defenceOrder, int skipSlot);
int Ov002_AiPickListIndex(int player, int effectId, int unused);
int Ov002_AiPickMonsterToSummonOrSet(int player, int *setMonster);
int Ov002_AiPickNextTribute(int player, int cardId, int mode, int chosenCount, u16 *chosen);
int Ov002_AiPickPreferredTributeFromMask(int player, int forSummon, u32 mask);
int Ov002_AiPickPriorityOrStrongSlot(int player, unsigned int mask, int excludeConditional);
int Ov002_AiPickRandomListCardExceptId(u32 excludedId);
int Ov002_AiPickRandomSlot(int player, unsigned int mask);
void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
int Ov002_AiPickWeakNonPrioritySlot(int player, unsigned int mask);
int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional);
int Ov002_AiScoreByHandLevel(int player, int handIndex);
int Ov002_AiScoreByStandbyCost(int player, int slotIndex);
int Ov002_AiScoreCard6808Target(int player, int slotIndex);
int Ov002_AiScoreCreatureSwapTarget(int player, int slotIndex);
int Ov002_AiScoreFaceDownFlipMonster(int player, int slotIndex);
int Ov002_AiScoreFaceUpFlipMonster(int player, int slot);
int Ov002_AiScoreOpposingHandCard(int player, int handIndex);
int Ov002_AiScorePatricianTarget(int player, int slotIndex);
int Ov002_AiScoreSlotWithoutFlag8(int player, int slotIndex);
int Ov002_AiShouldAvoidListCard(int effectId, int index);
int Ov002_AiWantsOpponentForTribute(Ov002Effect *effect, Ov002Effect *unusedPrevious);

#endif /* GAME_OV002_AI_TARGETS_H_ */
