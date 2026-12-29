#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplyOpponentEffectWithValue(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(1 - effect->player, effect->id, 1, effect->targets[2]);
    return 0;
}
