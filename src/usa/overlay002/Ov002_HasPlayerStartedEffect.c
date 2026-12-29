#include "../game/ov002_chain.h"
#include "../game/ov002_slot_effects.h"

int Ov002_HasPlayerStartedEffect(u16 id) {
    Ov002Effect effect = {0};
    effect.id = id;
    effect.category = 3;
    return Ov002_FindEffectRecord(&effect) != 0;
}
