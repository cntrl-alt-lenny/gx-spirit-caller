/* Queue duel commands for flags, effects, counters and life points. */
#ifndef GAME_OV002_QUEUE_H_
#define GAME_OV002_QUEUE_H_

#include "game/types.h"

void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kindAndParameter, u16 value);
void Ov002_QueueCardActivation(int player, int area, int copy);
void Ov002_QueueChangeCappedCounters(int player, int slot, int change);
void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);
int Ov002_QueueChangePosition(
        int player, int idx, int toggleFace, int minFlipKind, int sourceId, int other);
void Ov002_QueueChangeUncappedCounters(int player, int slot, int change);
/* Store the command and three arguments as four halfwords. */
void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
/* Attach the source card to the target slot with link kind 10. */
void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
void Ov002_QueueFlipCard(int player, int index, int checkFlip, int card, int extra);
void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
void Ov002_QueueFlipCardForActivation(int player, int slot);
void Ov002_QueueGainLifePoints(int side, int amount);
void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
/* This loss of life points is not a cost. */
void Ov002_QueueLoseLifePointsKindThree(int player, int amount);
void Ov002_QueueMarkBothPlayersActiveCardsById(int cardId);
void Ov002_QueueMarkPlayerActiveCardsById(int player, int cardId);
void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
void Ov002_QueueRemoveSlotEffectByKind(int player, int slot, int effect, int kind, int all);
void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);
void Ov002_QueueRemoveSlotEffectForCopy(int copy, int effect, int all);
void Ov002_QueueSetDuelFlag(int bit, int val);
void Ov002_QueueSetFieldSpell(int cardId);
void Ov002_QueueSetHandOpen(int player, int open);
void Ov002_QueueSetLifePoints(int player, int lifePoints);
void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
void Ov002_QueueSetSlotCounter(int player, int slot, int value);
void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount);
void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
void Ov002_QueueUpdateEffectNode(int player, int slot, int node, u16 kind, u16 value);
void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

#endif /* GAME_OV002_QUEUE_H_ */
