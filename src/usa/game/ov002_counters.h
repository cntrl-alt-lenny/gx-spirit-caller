/* Count counters on cards and check their limits. */
#ifndef GAME_OV002_COUNTERS_H_
#define GAME_OV002_COUNTERS_H_

#include "ov002_effect.h"

void Ov002_AddCountersToActiveCards(int cardId, int amount);
void Ov002_AddCountersToActiveCardsOf(int player, int cardId, int amount);
void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
int Ov002_CanIncreaseSlotCounter(int player, int slot);
int Ov002_CountCounters1439(int player, int slot);
int Ov002_CountCounters1A90(int player, int slot);
int Ov002_CountEnabledCardsWithCounter(int player, int cardId, int counter);
s32 Ov002_CountEnabledMonsters1A90(void);
int Ov002_CountEnabledSpellTrapsCounterAtLeast(int player, int id, int minimum);
int Ov002_CountMagicReflectorCounters(int player, int slot);
int Ov002_CountSpellCountersOf(int player);
int Ov002_CountSpellTrapsBelowCounterLimit(int player, int cardId);
int Ov002_GetSlotCounterBelowLimit(int player, int slot);
/* Return zero for a card without a counter limit. */
int Ov002_GetSlotSpellCounterCount(int player, int slot);
int Ov002_GetUncappedSlotCounterCount(int player, int slot);
int Ov002_IsOwnSpellCounterSource(Ov002Effect *effect, int side, int idx);
int Ov002_UpdateCard1810TurnCounter(void);

#endif /* GAME_OV002_COUNTERS_H_ */
