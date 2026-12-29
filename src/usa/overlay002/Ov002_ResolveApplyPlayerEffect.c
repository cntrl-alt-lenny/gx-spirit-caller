#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

/* Super Rejuvenation keeps its own copy as the value of the effect, the other cards keep 0. */
int Ov002_ResolveApplyPlayerEffect(Ov002Effect *effect) {
    u32 value = 0;

    if (effect->id == SUPER_REJUVENATION) {
        value = effect->copy;
    }
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, (u16)value);
    return 0;
}
