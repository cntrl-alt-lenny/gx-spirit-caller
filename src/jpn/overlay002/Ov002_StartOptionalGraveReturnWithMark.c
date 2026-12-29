#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartOptionalGraveReturnWithMark(Ov002Effect *effect, Ov002Effect *previous) {
    int r = Ov002_StartOptionalActivation(effect, previous);

    if (r < 0) {
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return r;
}
