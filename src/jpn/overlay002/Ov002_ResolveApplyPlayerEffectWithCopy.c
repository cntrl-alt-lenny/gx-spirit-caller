#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyPlayerEffectWithCopy(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(effect->player, effect->id, 4, effect->copy);
    return 0;
}
