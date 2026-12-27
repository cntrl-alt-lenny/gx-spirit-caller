#include "../game/ov002_effects.h"

void Ov002_RemoveEffectsById(int index, int effectId, int removeAll) {
    while (index != 0) {
        Ov002Node *node = &DUEL.nodes[index];
        int next = node->next;
        if (node->kind < FIRST_LINK_KIND && node->effectId == effectId) {
            Ov002_DeleteEffectNode(index);
            if (!removeAll) {
                return;
            }
        }
        index = next;
    }
}
