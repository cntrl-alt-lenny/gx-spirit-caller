#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindSlotNodeWhere(
        u32 player, u32 slot, int (*test)(Ov002Node *, u32), u32 context) {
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
