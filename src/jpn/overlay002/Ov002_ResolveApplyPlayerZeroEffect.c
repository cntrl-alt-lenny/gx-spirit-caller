#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplyPlayerZeroEffect(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(0, effect->id, 1, 0);
    return 0;
}
