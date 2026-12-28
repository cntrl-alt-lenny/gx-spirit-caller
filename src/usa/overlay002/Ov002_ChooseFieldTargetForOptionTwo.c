#include "../game/ov002_effect_steps.h"

extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ChooseFieldTargetForOptionTwo(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->targets[2]) {
    case 2:
        return Ov002_ChooseFieldTarget(effect, previous);
    default:
        return 1;
    }
}
