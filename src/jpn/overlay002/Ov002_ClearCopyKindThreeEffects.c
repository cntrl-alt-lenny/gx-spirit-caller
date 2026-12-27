#include "../game/ov002_effects.h"

void Ov002_ClearCopyKindThreeEffects(int copy) {
    int index = DUEL.records[copy].chain;
    int next;

    if (index == 0) {
        return;
    }
    do {
        Ov002Node *node = &DUEL.nodes[index];
        next = node->next;
        if (node->kind == 3) {
            Ov002_DeleteEffectNode(index);
        }
        index = next;
    } while (next != 0);
}
