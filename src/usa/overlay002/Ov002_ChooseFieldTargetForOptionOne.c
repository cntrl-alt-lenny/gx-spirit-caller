#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseFieldTargetForOptionOne(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->targets[2]) {
    case 1:
        return Ov002_ChooseFieldTarget(effect, previous);
    case 2:
        return 1;
    default:
        return 1;
    }
}
