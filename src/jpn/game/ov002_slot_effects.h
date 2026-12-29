/* Query effects, links and attachments on field slots and card copies. */
#ifndef GAME_OV002_SLOT_EFFECTS_H_
#define GAME_OV002_SLOT_EFFECTS_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

void Ov002_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
int Ov002_CanAttachUnionToSlot(Ov002Effect *self, int a, int b);
void Ov002_ClearEffectsReferringToCopy(Ov002CardWord *card);
int Ov002_ClearFairyBoxLinks(void);
void Ov002_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);
void Ov002_ClearSlotAndEffects(void *p);
void Ov002_ConvertControlLinks(int player, int slot);
int Ov002_CopyHasEffect(int copy, int effectId);
int Ov002_CountBattleLinksById(int player, int slot, int sourceId);
int Ov002_CountCopyEffects(int copy, int effectId);
int Ov002_CountEffectiveLinksFromPlayer(int player, int slot, int sourceId, int sourcePlayer);
int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
int Ov002_CountEnabledBattleLinksById(int player, int slot, int sourceId);
int Ov002_CountEnabledLinksFromPlayer(int player, int slot, int sourceId, int sourcePlayer);
int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
int Ov002_CountSlotEffects(int player, int slot, int effectId);
int Ov002_CountSlotEffectsByKind(int player, int slot, int effectId, int kind);
int Ov002_CountSlotEffectsByValue(int player, int slot, int effectId, int value);
int Ov002_CountSlotLinksById(int player, int slot, int sourceId);
u16 Ov002_FindActiveLinkSourceByFlag5(int side, int slot, int sourceId, int flag5);
u16 Ov002_FindAttachedUnion(int player, int slot, int requireActive);
u16 Ov002_FindLinkSourceById(int side, int slot, int sourceId, int requireActive);
int Ov002_FindSlotEffectIndexByValue(int side, int slot, int effectId, int value);
u16 Ov002_GetCaptureSource(int side, int slot);
int Ov002_GetCopyEffectValue(int copy, int effectId);
int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId);
int Ov002_GetEquippedSlot(int player, int slot);
int Ov002_GetLowestSteelScorpionValue(int player, int slot);
int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
int Ov002_GetSlotEffectValueByKind(int player, int slot, int effectId, int kind);
int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);
int Ov002_HasDisablingLinkFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);
int Ov002_HasPlayerStartedEffect(u16 id);
int Ov002_IsCardEffectNegated(Ov002Effect *self);
int Ov002_IsSlotTargetedBySlot(int a, int b, unsigned int c, unsigned int d);
int Ov002_LacksSetBlockingPlayerEffect(int arg);
void Ov002_ProcessFaceDownSlotLinks(int player, int slot);
void Ov002_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot);
void Ov002_RetargetSlotLinks(int oldSource, u16 newSource);
void Ov002_SetSlotEffectsDisabled(int a, int b, int c);
int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
int Ov002_SlotHasCurrentTurnEffectValue(int player, int slot, int effectId, int value);
int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_SumSlotEffectValues(int player, int slot, int effectId);
void Ov002_UnlinkViserDesOnControlChange(int from, int to);

#endif /* GAME_OV002_SLOT_EFFECTS_H_ */
