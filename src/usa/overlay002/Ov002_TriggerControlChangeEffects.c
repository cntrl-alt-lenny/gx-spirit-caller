#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"

/* Ov002Node with the source as a bit field, which the code here needs to match. */
struct Node { u16 source:16; u16 kind:4; u16 rest:12; u16 value; u16 next; };
extern struct Node gOv002_Duel_EffectNodes[];

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

/* For a card moving to the other side; from and to are player | slot << 8. Each Ekibyo Drakmord
 * equipped to it gets its counter updated. 0x118a and 0x11c9 trigger when they go to a Monster
 * slot with no counter in the slot they leave; the counter is then set on the new one. */
void Ov002_TriggerControlChangeEffects(int from, int to) {
    int player = from & 0xff;
    int slot = (from >> 8) & 0xff;
    int newPlayer = to & 0xff;
    int newSlot = (to >> 8) & 0xff;
    int link;
    int cardId;
    Ov002Slot *entry;

    if (player == newPlayer)
        return;
    if (DUEL.players[player & 1].slots[slot].active == 0)
        return;
    link = DUEL.players[player & 1].slots[slot].chain;
    while (link != 0) {
        int source = gOv002_Duel_EffectNodes[link].source;
        int sourcePlayer = source & 0xff;
        int kind = gOv002_Duel_EffectNodes[link].kind;
        int sourceSlot = (source >> 8) & 0xff;
        link = gOv002_Duel_EffectNodes[link].next;
        if (kind == 10) {
            int sourceId = DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id;
            switch (sourceId) {
            case EKIBYO_DRAKMORD:
                Ov002_QueueIncrementOrResetSlotCounter(sourcePlayer, sourceSlot, 0);
                break;
            }
        }
    }
    cardId = Ov002_GetSlotCardId(player, slot);
    if (cardId != 0x118a && cardId != 0x11c9)
        return;
    if (newSlot >= MONSTER_SLOTS)
        return;
    if (DUEL.players[player & 1].slots[slot].counter != 0)
        return;
    entry = &DUEL.players[player & 1].slots[slot];
    cardId = Ov002_GetSlotCardId(player, slot);
    if (Ov002_TryTriggerEffect(SLOT_TRIGGER(newPlayer, newSlot, cardId),
                (u16)(entry->card.player + (entry->card.index << 1)), 0) == 0)
        return;
    Ov002_QueueSetSlotCounter(newPlayer, newSlot, 1);
}
