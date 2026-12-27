#include "../game/ov002_effects.h"

void Ov002_RemoveLinksBySource(int index, u16 source, int removeAll) {
    if (index == 0) {
        return;
    }
    do {
        Ov002Node *node = &DUEL.nodes[index];
        unsigned kind = node->kind;
        int next = node->next;
        if (kind >= FIRST_LINK_KIND && node->source == source) {
            Ov002_DeleteEffectNode(index);
            if (removeAll == 0) {
                return;
            }
        }
        index = next;
    } while (index != 0);
}
