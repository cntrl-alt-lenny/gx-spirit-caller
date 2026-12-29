#ifndef GAME_CARD_RULES_H_
#define GAME_CARD_RULES_H_

/* Summoning conditions, effects and limits on counters. */

extern int Card_AllowsFusionSubstitute(int x);
extern int Card_AllowsFusionSummon(int cardId);
extern int Card_AllowsSpecialSummonResponse(int a);
extern int Card_CanBeNormalSummoned(int arg);
extern int Card_CanSpecialSummonByEffect(int a);
extern int Card_CannotChangeControl(int x);
extern int Card_GetCardNeededForSummon(int x);
extern int Card_GetFlipKind(int id);
extern int Card_GetLvFamily(int id);
extern int Card_GetSpellCounterLimit(int card);
extern int Card_GetSlotCounterLimit(int id);
extern int Card_GetSpecialSummonOnlyKind(int a);
extern int Card_GetSpellSpeed(int id);
extern int Card_HasHandActivation(int x);
extern int Card_HasUncappedCounters(int x);
extern int Card_ListNamedSummonTargets(int card, int *out);
extern int Card_TracksSpellActivation(int x);

#endif /* GAME_CARD_RULES_H_ */
