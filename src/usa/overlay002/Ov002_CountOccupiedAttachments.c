#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"

int Ov002_CountOccupiedAttachments(int player, int targetSlot) {
    int count;
    u16 index;

    count = 0;
    index = SLOT(player, targetSlot).chain;
    if (index == 0) {
        return count;
    }

    do {
        Ov002Node *node = &DUEL.nodes[index];
        u16 next = node->next;

        if (node->kind >= FIRST_ATTACHMENT_KIND) {
            u16 source = node->source;
            u8 side = source;
            u8 slot = source >> 8;
            Ov002CardWord *card = &SLOT(side, slot).card;
            if (card->id != 0) {
                count++;
            }
        }
        index = next;
    } while (index != 0);
    return count;
}
