#include "game/ov002_command_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field.h"

extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

/* Queues a change of the slot's counters of one effect. When that leaves no 0x1a90 counter, each
 * active 0x1a9c joined to the slot by a kind 7 link is destroyed. */
void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId)
{
    int count = Ov002_CountSlotEffects(player, slot, effectId);
    u16 next;
    Ov002_QueueCommand((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS, slot,
            (short)amount, effectId);
    if (effectId != 0x1a90) return;
    if (count + amount > 0) return;
    next = DUEL.players[player & 1].slots[slot].chain;
    while (next != 0) {
        Ov002Node *node = &DUEL.nodes[next];
        int kind = node->kind;
        next = node->next;
        if (kind == 7) {
            int sourcePlayer = (unsigned char)node->source;
            int sourceSlot = (unsigned char)(node->source >> 8);
            if (DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id == 0x1a9c) {
                u32 flags = DUEL.players[sourcePlayer & 1].slots[sourceSlot].flags;
                u16 face = DUEL.players[sourcePlayer & 1].slots[sourceSlot].active;
                if (EFFECT_ACTIVE(face, flags)) {
                    Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, 0, 0);
                }
            }
        }
    }
}
