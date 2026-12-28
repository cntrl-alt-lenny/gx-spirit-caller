#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

int Ov002_CanActivateWithTargetsOnBothSides(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_CountFittingSlotsOf(effect, effect->player) != 0 ? 2 : 0;
}
