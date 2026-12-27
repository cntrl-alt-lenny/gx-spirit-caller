#include "../game/ov002_effects.h"

int Ov002_GetEffectValueFromSlot(Ov002Slot *slot, int effectId) {
    Ov002Node *node = Ov002_FindEffectNode(slot->chain, effectId);

    if (node != 0) {
        return node->value;
    }
    return -1;
}
