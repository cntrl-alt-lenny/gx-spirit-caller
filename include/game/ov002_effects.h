/* A lasting effect belongs to a field slot, a saved battle slot or a card copy. */
#ifndef GAME_OV002_EFFECTS_H_
#define GAME_OV002_EFFECTS_H_

#include "ov002_battle.h"

enum { FIRST_LINK_KIND = 6, FIRST_ATTACHMENT_KIND = 10, CAPTURE_LINK = 13 };
#define NO_LINK 0xffff

/* Some loops advance from the player base, keeping the slot offset in each load. */
#define CURSOR_SLOT(cursor) (*(Ov002Slot *)((char *)(cursor) + 0x30))
#define ROW_BYTES(player) ((char *)&DUEL.players[(player) & 1])

/* Interior labels used for walks that start at the chain head or the node table. */
extern char gOv002_SavedBattleSlots_Chain[];
extern char gOv002_DuelCardRecords_Chain[];
extern Ov002Node gOv002_Duel_EffectNodes[];
#define SAVED_CHAIN(side) (*(u16 *)(gOv002_SavedBattleSlots_Chain + SLOT_OFFSET(side)))
#define COPY_CHAIN(copy) (*(u16 *)(gOv002_DuelCardRecords_Chain + (copy) * (int)sizeof(Ov002CardRecord)))

int Ov002_FindFreeEffectNode(int unused);
void Ov002_DeleteEffectNode(int index);
void Ov002_RemoveLinksBySource(int index, u16 source, int removeAll);
void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
void Ov002_RemoveEffectsByPairAndValue(int index, int pair, int value, int removeAll);

Ov002Node *Ov002_FindEffectNode(int index, int effectId);
Ov002Node *Ov002_FindEffectNodeByKind(int index, int effectId, int kind);
Ov002Node *Ov002_FindCurrentTurnEffect(int index, int effectId, int value);
int Ov002_CountEffectNodes(int index, int effectId);
int Ov002_CountEffectNodesByKind(int index, int effectId, int wantedKind);
int Ov002_CountEffectNodesByValue(u32 index, int effectId, int value);
int Ov002_CountMatchingLinks(int player, int index, int sourceId, int requireEnabled,
        int spellMask, int trapMask);
int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

void Ov002_AppendCopyEffect(int copy, int kindAndParameter, int pair, int value);
void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
void Ov002_ClearCopyKindThreeEffects(int copy);
void Ov002_ClearFaceDownEffects(int player, int slot);
void Ov002_ClearMoveEffectsExceptRevival(Ov002Slot *slot);
int Ov002_ClearSlotEffectChain(Ov002Slot *slot);
Ov002Node *Ov002_FindNodeWhereFromSlot(
        Ov002Slot *slot, int (*test)(Ov002Node *, void *), void *context);
Ov002Node *Ov002_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov002Node *, void *), void *context);
int Ov002_GetEffectValueFromSlot(Ov002Slot *slot, int effectId);
void Ov002_HandleSlotDepartureEffects(
        SlotDepartureEvent event, Ov002Slot *self, int causeId, u32 flags);
int Ov002_IsReaperTargetingNode(Ov002Node *node, void *unusedContext);
int Ov002_KeepLowestSteelScorpionValue(Ov002Node *node, void *context);
void Ov002_QueueDependentDepartures(Ov002Slot *self, int player, int slot, int flags);
int Ov002_QueueHalfLifePointCostRefund(Ov002Node *node, void *context);
void Ov002_RemoveEffectsByKindAndPair(int index, int pair, int kind, int removeAll);
void Ov002_QueueRemoveFieldLinksFromSlot(int lo, int hi);
/* Queue the effect unless the slot is unaffected. */
int Ov002_TryAddSlotEffect(
        Ov002Effect *effect, int player, int slot, u16 keyOrSource, u16 kindAndParameter,
        u16 value);
int Ov002_TryTriggerLinkedNitroUnit(Ov002Node *p, void *context);
int Ov002_UpdateDisabledSlotEffects(void);
void Ov002_UpdateEffectNode(int unusedPlayer, int unusedSlot, int index, int kind, int value);

#endif /* GAME_OV002_EFFECTS_H_ */
