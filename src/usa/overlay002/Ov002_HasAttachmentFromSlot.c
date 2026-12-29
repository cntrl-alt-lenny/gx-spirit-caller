#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot) {
    u16 index;

    index = SLOT(player, targetSlot).chain;
    if (index != 0) {
        do {
            Ov002Node *node = &DUEL.nodes[index];
            index = node->next;
            if (node->kind >= FIRST_ATTACHMENT_KIND) {
                int source = node->source;
                u8 side = source;
                u8 slot = source >> 8;
                if (side == sourcePlayer && slot == sourceSlot) {
                    return 1;
                }
            }
        } while (index != 0);
    }
    return 0;
}
