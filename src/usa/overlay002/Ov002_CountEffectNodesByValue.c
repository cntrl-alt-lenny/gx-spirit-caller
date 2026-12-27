#include "../game/ov002_effects.h"

int Ov002_CountEffectNodesByValue(u32 index, int effectId, int value) {
    int count = 0;
    Ov002Node *node;

    if (index != 0) {
        do {
            node = &DUEL.nodes[index];
            index = node->next;
            if (node->kind < FIRST_LINK_KIND) {
                if (node->effectId == effectId && node->value == value) {
                    count++;
                }
            }
        } while (index != 0);
    }
    return count;
}
