#include "../game/ov002_effects.h"

int Ov002_ClearSlotEffectChain(Ov002Slot *slot) {
    u16 index;
    u16 next;

    index = slot->chain;
    while (index != 0) {
        next = DUEL.nodes[index].next;
        Ov002_DeleteEffectNode(index);
        index = next;
    }
    return index;
}
