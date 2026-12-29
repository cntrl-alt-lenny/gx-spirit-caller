#include "../game/ov002_effects.h"
#include "game/card_ids.h"

void Ov002_ClearMoveEffectsExceptRevival(Ov002Slot *slot) {
    unsigned index;
    Ov002Node *node;
    unsigned next;

    index = slot->chain;
    if (index == 0) {
        return;
    }
    do {
        node = &DUEL.nodes[index];
        next = node->next;
        if (node->kind >= FIRST_LINK_KIND || node->effectId != 0x164f) {
            Ov002_DeleteEffectNode(index);
        }
        index = next;
    } while (index != 0);
}
