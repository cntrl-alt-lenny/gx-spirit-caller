#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_HasDisablingLinkFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot) {
    u16 index;

    index = SLOT(player, targetSlot).chain;
    if (index != 0) {
        do {
            Ov002Node *node = &DUEL.nodes[index];
            int valid;
            index = node->next;
            valid = node->kind >= FIRST_ATTACHMENT_KIND;
            switch (node->kind) {
            case 6:
            case 7:
                if ((node->parameter & 1) > 0) {
                    valid = 1;
                }
                break;
            }
            if (valid) {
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
