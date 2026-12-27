#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindEffectNode(int index, int effectId) {
    Ov002Node *node;

    while (index != 0) {
        node = &DUEL.nodes[index];
        index = node->next;
        if (node->kind < FIRST_LINK_KIND && node->effectId == effectId) {
            return node;
        }
    }
    return 0;
}
