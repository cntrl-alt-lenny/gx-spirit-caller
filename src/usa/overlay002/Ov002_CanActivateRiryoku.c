#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateRiryoku(Ov002Effect *effect, Ov002Effect *previous) {
    int count = Ov002_CountFittingSlots(effect);

    if (count < 2) {
        return 0;
    }
    return 2;
}
