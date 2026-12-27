#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindCurrentTurnEffect(int index, int effectId, int value) {
    while (index != 0) {
        Ov002Node *node = &DUEL.nodes[index];
        int next = node->next;
        if (node->kind != 1 && node->kind != 2) {
            goto advance;
        }
        if (node->effectId != effectId) {
            goto advance;
        }
        if (node->parameter != 0) {
            goto advance;
        }
        if (value >= 0 && value != node->value) {
            goto advance;
        }
        return node;
    advance:
        index = next;
    }
    return 0;
}
