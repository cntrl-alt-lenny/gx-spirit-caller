#include "../game/ov002_effect_steps.h"

int Ov002_ResolveApplyKindFourPlayerEffect(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 4, 0);
    return 0;
}
