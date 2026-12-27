#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalActivation(void *effect, int previous);

int func_ov002_021fbab8(Ov002Effect *effect, int previous) {
    if (effect->value != 0) {
        return 1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
