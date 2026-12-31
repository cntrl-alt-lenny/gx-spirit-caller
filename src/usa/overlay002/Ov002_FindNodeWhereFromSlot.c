#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindNodeWhereFromSlot(
        Ov002Slot *slot, int (*test)(Ov002Node *, void *), void *context) {
    unsigned short index = slot->chain;
    Ov002Node *node;

    while (index != 0) {
        node = &DUEL.nodes[index];
        index = node->next;
        if (test(node, context)) {
            return node;
        }
    }
    return 0;
}
