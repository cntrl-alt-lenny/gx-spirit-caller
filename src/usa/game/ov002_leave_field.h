/* Destroy, tribute, return or remove cards on the field. */
#ifndef GAME_OV002_LEAVE_FIELD_H_
#define GAME_OV002_LEAVE_FIELD_H_

#include "ov002_effect.h"

int Ov002_CanMoveSlotByEffect(
        Ov002Effect *effect, int player, int slot, int destination, int destroys);
int Ov002_CanRemoveSlotFromPlay(int player, int slot, int unusedCardId);
/* Tokens cannot go to the Graveyard. */
int Ov002_CanSlotGoToGrave(int player, int index);
int Ov002_Destroy1914Without1784(void);
int Ov002_DestroyBackRow1760Or1765Without173C(void);
int Ov002_DestroyEndPhaseMonsters(u32 turnPlayer, int effectId);
void Ov002_DestroyLinkedSlotsByKind(int player, int slot, int kind);
void Ov002_DestroyMatchingEquips(unsigned player, int slot, int cardId, int destroyNext);
/* Request destruction of the slot's current card, regardless of its copy number. */
int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);
int Ov002_DestroyNewerDuplicateMonster(int id);
int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
int Ov002_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
int Ov002_DestroySlotToDeckOrExtra(Ov002Effect *effect, int player, int slot);
int Ov002_DestroySlots(Ov002Effect *effect, int mask);
unsigned int Ov002_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);
int Ov002_DestroyValidTargetSlots(Ov002Effect *effect);
/* Only disable the slot if it still holds this copy. */
void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
int Ov002_GetRemoveInsteadMask(void);
int Ov002_GoesToGrave(int copy);
int Ov002_GoesToGraveByOwnerAndKind(int owner, int kind);
void Ov002_MarkLeavingSlots(int player, int slot, int flags, int sourceId, int opposing);
int Ov002_MoveSlotByEffect(Ov002Effect *effect, int player, int slot, int otherPlayer, int kind);
u32 Ov002_MoveSlotsByEffect(Ov002Effect *effect, u32 mask, int kind, int flags);
int Ov002_RemoveOwnSlotFromPlay(int player, int slot, int flags);
int Ov002_RemoveSlotAndKeepEffects(Ov002Effect *effect, int player, int slot, int flags);
int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);
int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
/* Fusion Monsters return to the Extra Deck. */
int Ov002_ReturnSlotToDeckBottom(Ov002Effect *effect, int player, int slot);
int Ov002_ReturnSlotToDeckBySourceId(int player, int slot, int opposingEffect, u16 sourceCardId);
int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);
int Ov002_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);
int Ov002_ReturnSlotToOpposingDeck(Ov002Effect *effect, int player, int slot);
int Ov002_ReturnSlotsToDeck(Ov002Effect *effect, int mask);
int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);
int Ov002_SendSlotToGrave(Ov002Effect *effect, int player, int slot);
int Ov002_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect,
    unsigned short sourceCardId);
int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);
int Ov002_SendSlotsToGrave(Ov002Effect *effect, int mask);
void Ov002_SendSlotsWithoutSourceId(Ov002Effect *effect, int mask);
void Ov002_TributeOwnSlot(int player, int slot);
int Ov002_TributeOwnSlots(int player, int mask);
int Ov002_TributeSlot(Ov002Effect *effect, int player, int slot);
int Ov002_TributeSlots(Ov002Effect *effect, int mask);
int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);

#endif /* GAME_OV002_LEAVE_FIELD_H_ */
