#include "game/ov002_command_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field.h"

enum { LINK_KIND_EQUIP = 10, EVENT_LINKED = 0x18 };

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_RecordEvent(int event, u32 details);

/* Queues a link of the given kind from the source slot to the target slot, each player | slot << 8.
 * Records the event, and an active 0x13c3 or 0x186b target reacts. */
void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind) {
    int sourcePlayer = (u8)source;
    int sourceSlot = (u8)(source >> 8);
    int targetPlayer = (u8)target;
    int targetSlot = (u8)(target >> 8);
    if (kind == LINK_KIND_EQUIP) {
        switch (DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id) {
        case 0x13ea:
            Ov002_QueueSetSlotCounter(sourcePlayer, sourceSlot, 1 - targetPlayer);
            break;
        }
        Ov002_QueueIncrementOrResetSlotCounter(sourcePlayer, sourceSlot, 0);
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_LINK_SLOTS),
            source, target, (u16)kind);
    {
        u32 flags = DUEL.players[targetPlayer & 1].slots[targetSlot].flags;
        int bit6 = (flags >> 6) & 1;
        int bits1And2 = ((flags >> 1) | (flags >> 2)) & 1;
        int face = DUEL.players[targetPlayer & 1].slots[targetSlot].active;
        int faceAndNotBit6 = face & ~bit6;
        if (faceAndNotBit6 & ~bits1And2) {
            switch (Ov002_GetSlotCardId(targetPlayer, targetSlot)) {
            case 0x13c3: {
                Ov002CardWord *card =
                        &DUEL.players[targetPlayer & 1].slots[targetSlot].card;
                int cardId = Ov002_GetSlotCardId(targetPlayer, targetSlot);
                u16 copy = (u16)(card->index * 2 + card->player);
                u32 trigger = (((u32)targetPlayer << 31) & 0x80000000) | 0x200000;
                trigger |= (u32)EVENT_LINKED << 25;
                trigger |= (targetSlot << 16) & 0x1f0000;
                Ov002_TryTriggerEffect(trigger | (u16)cardId, copy, source | ((u32)target << 16));
                break;
            }
            case 0x186b:
                Ov002_QueueSetSlotFlag(targetPlayer, targetSlot, 5, 1);
                break;
            }
        }
    }
    Ov002_RecordEvent(EVENT_LINKED, source | ((u32)target << 16));
}
