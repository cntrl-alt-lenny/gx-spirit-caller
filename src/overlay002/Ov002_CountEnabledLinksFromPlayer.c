#include "game/ov002_effects.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

int Ov002_CountEnabledLinksFromPlayer(int player, int slot, int sourceId, int sourcePlayer) {
    u16 index = SLOT(player, slot).chain;
    int count = 0;

    while (index != 0) {
        Ov002Node *node = &DUEL.nodes[index];
        int source = node->source;
        u32 kind = node->kind;
        index = node->next;
        if (kind >= FIRST_LINK_KIND && kind <= 11) {
            int side = source & 0xff;
            int sourceSlot = ((int)(u16)source >> 8) & 0xff;
            int cardId = Ov002_GetSlotCardId(side, sourceSlot);
            if (sourcePlayer == side) {
                u32 flags = SLOT(side, sourceSlot).flags;
                if (((flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) == 0 && cardId == sourceId) {
                    count++;
                }
            }
        }
    }
    return count;
}
