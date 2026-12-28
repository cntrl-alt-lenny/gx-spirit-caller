#include "../game/ov002_effect_steps.h"

extern void Ov002_TrySetFaceDownDefence(Ov002Effect *self, int player, int idx);

int Ov002_ResolveSetSelfFaceDownDefence(Ov002Effect *effect) {
    Ov002_TrySetFaceDownDefence(effect, effect->player, effect->slot);
    return 0;
}
