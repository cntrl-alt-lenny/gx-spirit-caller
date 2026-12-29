#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindCurrentTurnEffect(int index, int effectId, int value) {
    int next;
    for (; index != 0; index = next) {
        Ov002Node *node = &DUEL.nodes[index];
        next = node->next;
        if (node->kind != 1 && node->kind != 2) {
            continue;
        }
        if (node->effectId != effectId) {
            continue;
        }
        if (node->parameter != 0) {
            continue;
        }
        if (value >= 0 && value != node->value) {
            continue;
        }
        return node;
    }
    return 0;
}
