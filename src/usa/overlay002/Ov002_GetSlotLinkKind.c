#include "../game/ov002_effects.h"

int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot) {
    Ov002CardWord *card;
    unsigned int kind;
    u16 index;
    Ov002Slot *row;

    row = DUEL.players[player & 1].slots;
    card = &row[slot].card;
    if (card->id == 0) {
        return 0;
    }

    index = DUEL.players[player & 1].slots[slot].chain;
    if (index == 0) {
        goto not_found;
    }

    do {
        Ov002Node *node = &DUEL.nodes[index];
        u16 next;

        kind = node->kind;
        next = node->next;
        if (kind >= FIRST_LINK_KIND) {
            u16 source = node->source;
            u8 side = source;
            u8 position = source >> 8;
            if (side == sourcePlayer && position == sourceSlot) {
                return kind;
            }
        }
        index = next;
    } while (index != 0);

not_found:
    return 0;
}
