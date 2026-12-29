#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

void Ov002_RetargetSlotLinks(int oldSource, u16 newSource) {
    int oldPlayer = oldSource & 0xff;
    int oldSlot = (oldSource >> 8) & 0xff;
    unsigned index;
    int player, slot;

    for (player = 0; player < 2; player++) {
        Ov002Player *row = &DUEL.players[player & 1];
        for (slot = 0; slot <= FIELD_SLOT; slot++) {

            if (row->slots[slot].card.id != 0 && (index = row->slots[slot].chain) != 0) {
                do {
                    Ov002Node *node = &DUEL.nodes[index];
                    index = node->next;
                    if (node->kind >= FIRST_LINK_KIND) {
                        int sourcePlayer = node->source & 0xff;
                        int sourceSlot = (node->source >> 8) & 0xff;
                        if (sourcePlayer == oldPlayer && sourceSlot == oldSlot) {
                            node->source = newSource;
                        }
                    }
                } while (index != 0);
            }
        }
    }
}
