#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateShiftingShadows(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_CountFittingSlots(effect) >= 2) {
        return 2;
    }
    return 0;
}
