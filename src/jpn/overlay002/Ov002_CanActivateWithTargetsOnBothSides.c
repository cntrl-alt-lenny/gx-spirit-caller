#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithTargetsOnBothSides(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_CountFittingSlotsOf(effect, effect->player) != 0 ? 2 : 0;
}
