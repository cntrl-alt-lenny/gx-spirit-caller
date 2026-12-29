#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartNeosFusionReturn(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->value != 0) {
        return 1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
