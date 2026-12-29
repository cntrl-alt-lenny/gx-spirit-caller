#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseFieldTargetForOptionTwo(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->targets[2]) {
    case 2:
        return Ov002_ChooseFieldTarget(effect, previous);
    default:
        return 1;
    }
}
