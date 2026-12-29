#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CopyHasEffect(int copy, int effectId) {
    return Ov002_FindEffectNode(COPY_CHAIN(copy), effectId) != 0;
}
