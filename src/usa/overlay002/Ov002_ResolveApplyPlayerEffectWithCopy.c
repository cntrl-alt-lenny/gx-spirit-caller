#include "../game/ov002_effect_steps.h"

int Ov002_ResolveApplyPlayerEffectWithCopy(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 4, effect->copy);
    return 0;
}
