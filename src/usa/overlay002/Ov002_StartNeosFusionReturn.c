#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_StartNeosFusionReturn(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->value != 0) {
        return 1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
