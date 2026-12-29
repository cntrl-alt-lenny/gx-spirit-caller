#include "../game/ov002_effect_steps.h"

int Ov002_ResolveSetSelfFaceDownDefence(Ov002Effect *effect) {
    Ov002_TrySetFaceDownDefence(effect, effect->player, effect->slot);
    return 0;
}
