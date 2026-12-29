/* Record duel events and trigger the effects that respond to them. */
#ifndef GAME_OV002_EVENTS_H_
#define GAME_OV002_EVENTS_H_

typedef union {
    unsigned int packed;
    struct { unsigned int amount : 16, side : 1, : 15; } bits;
} Ov002LifePointEvent;

#include "ov002_effect.h"

int Ov002_AllowsDuplicateTrigger(int id);
int Ov002_ApplyCrushCardVirus(void);
int Ov002_ApplyDeckDevastationVirus(void);
int Ov002_ApplyFatalAbacus(void);
int Ov002_ApplyFirePrincess(void);
int Ov002_ApplyGuardPenalty(void);
int Ov002_ApplyMagicalThorn(void);
void Ov002_ApplyRoyalWritOfTaxation(int cardId);
int Ov002_ApplySkullInvitation(void);
int Ov002_ApplySolemnWishes(void);
/* On a remote turn, starting or ending a group can send a link message. */
void Ov002_BeginEventGroup(void);
void Ov002_BeginEventGroupKeepingEvents(void);
int Ov002_CheckEffectActivation(Ov002Effect *effect, Ov002Effect *other);
void Ov002_EndEventGroup(void);
int Ov002_GetStandbyLifePointCost(int cardId);
int Ov002_IsDamageStepReplyAllowed(int id, int event);
int Ov002_IsTriggerEventMissing(Ov002Effect *self);
int Ov002_MatchesArchfiendDieRoll(int id, int roll);
int Ov002_MatchesEventReplyFilter(int side, int card);
int Ov002_MatchesTreasureMapResponse(Ov002Effect *self, int value);
int Ov002_OfferStandbyEffect(int player, int cardId);
void Ov002_QueueEffectForEvent(u32 trigger, int copy);
void Ov002_QueueEffectWithoutValue(int trigger, int copy);
void Ov002_QueuePackedEffect(int queue, u32 trigger, int copy, u32 value);
void Ov002_RecordEvent(int event, u32 details);
int Ov002_ScanBothBackRowEffects(int cardId);
int Ov002_ScanBothMonsterEffects(int player, int cardId);
int Ov002_ScanPlayerBackRowEffects(int player, int cardId);
int Ov002_ScanPlayerMonsterEffects(int player, int cardId);
int Ov002_ScanStandbyMonsterEffects(int player, int cardId);
int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);
int Ov002_Trigger17C9AfterPairedDestruction(void);
int Ov002_TriggerAfterDamageEffects(int player);
int Ov002_TriggerAreaEffectById(int player, u32 cardId);
int Ov002_TriggerCardOfSafeReturn(void);
void Ov002_TriggerControlChangeEffects(int from, int to);
void Ov002_TriggerDarkRoomOfNightmare(int player);
int Ov002_TriggerDestinyHeroDiamondDudeEffect(int player, int cardId, int copy);
int Ov002_TriggerEffectFromCounter(int cardId);
int Ov002_TriggerEndPhaseGraveEffect(int turnPlayer, int effectId);
int Ov002_TriggerEndPhaseNeosFusions(int turnPlayer, int effectValue);
int Ov002_TriggerEndPhaseNeosFusionsWithOne(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_TriggerEndPhaseNeosFusionsWithZero(int turnPlayer, int unused1, int unused2, int unused3);
void Ov002_TriggerForcedRequisition(int player);
int Ov002_TriggerHarpiesHuntingGround(void);
int Ov002_TriggerMarkedCardEffect(int cardId);
void Ov002_TriggerMysteriousPuppeteer(int summonPlayer, int summonSlot);
int Ov002_TriggerSavedStandbyEffect(int player, int area, int effectId);
int Ov002_TriggerStandbyLevelUpEffects(u32 turnPlayer);
int Ov002_TriggerUnusedStandbyGraveCard(u32 player, int cardId);
int Ov002_TryTriggerEffect(int trigger, int copy, int value);

#endif /* GAME_OV002_EVENTS_H_ */
