#include "../game/ov002_effects.h"

void Ov002_RemoveEffectsByPairAndValue(int index, int pair, int value, int removeAll) {
    Ov002Node *node;
    int next;

    if (index == 0) {
        return;
    }
    do {
        node = &DUEL.nodes[index];
        next = node->next;
        if (node->value == value && node->pair == pair) {
            Ov002_DeleteEffectNode(index);
            if (removeAll == 0) {
                return;
            }
        }
        index = next;
    } while (next != 0);
}
