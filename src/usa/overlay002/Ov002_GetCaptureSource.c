#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

u16 Ov002_GetCaptureSource(int side, int slot) {
    int player = side & 1;
    u16 index = DUEL.players[player].slots[slot].chain;

    while (index != 0) {
        Ov002Node *node = &DUEL.nodes[index];
        u16 kind = node->kind;
        u16 next = node->next;
        if (kind == CAPTURE_LINK) {
            return node->source;
        }
        index = next;
    }
    return NO_LINK;
}
