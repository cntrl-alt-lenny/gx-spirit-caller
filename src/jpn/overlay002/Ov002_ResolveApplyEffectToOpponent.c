#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplyEffectToOpponent(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(1 - effect->player, effect->id, 17, 0);
    return 0;
}
