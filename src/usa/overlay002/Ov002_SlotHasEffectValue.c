#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value) {
    int player = side & 1;
    u16 index = DUEL.players[player].slots[slot].chain;

    while (index != 0) {
        Ov002Node *node = &DUEL.nodes[index];
        u16 kind = node->kind;
        u16 next = node->next;
        if (kind < FIRST_LINK_KIND) {
            if (node->effectId == effectId && node->value == value) {
                return 1;
            }
        }
        index = next;
    }
    return 0;
}
