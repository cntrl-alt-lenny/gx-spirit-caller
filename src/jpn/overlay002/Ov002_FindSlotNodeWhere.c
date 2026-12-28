#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov002Node *, void *), void *context) {
    u16 index = SLOT(player, slot).chain;
    Ov002Node *node;

    while (index != 0) {
        node = &DUEL.nodes[index];
        index = node->next;
        if (test(node, context) != 0) {
            return node;
        }
    }
    return 0;
}
