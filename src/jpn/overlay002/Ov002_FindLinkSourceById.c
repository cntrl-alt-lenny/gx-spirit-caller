#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

u16 Ov002_FindLinkSourceById(int side, int slot, int sourceId, int requireActive) {
    int player = side & 1;
    u16 index = DUEL.players[player].slots[slot].chain;

    if (index != 0) {
        do {
            Ov002Node *node = &DUEL.nodes[index];
            u16 next = node->next;
            if (node->kind >= FIRST_LINK_KIND) {
                int source = node->source;
                int sourcePlayer, sourceSlot;
                sourceSlot = (source >> 8) & 0xff;
                sourcePlayer = source & 0xff;
                if (sourceId == Ov002_GetSlotCardId(sourcePlayer, sourceSlot)) {
                    if (requireActive != 0) {
                        u32 flags = SLOT(sourcePlayer, sourceSlot).flags;
                        u32 faceUp = SLOT(sourcePlayer, sourceSlot).faceUp;
                        if (!(EFFECT_ACTIVE(faceUp, flags))) {
                            index = next;
                            continue;
                        }
                    }
                    return source;
                }
            }
            index = next;
        } while (index != 0);
    }
    return NO_LINK;
}
