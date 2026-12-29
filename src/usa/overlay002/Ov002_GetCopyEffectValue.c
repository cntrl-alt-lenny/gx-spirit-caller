#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_GetCopyEffectValue(int copy, int effectId) {
    Ov002Node *node = Ov002_FindEffectNode(COPY_CHAIN(copy), effectId);

    return node ? node->value : -1;
}
