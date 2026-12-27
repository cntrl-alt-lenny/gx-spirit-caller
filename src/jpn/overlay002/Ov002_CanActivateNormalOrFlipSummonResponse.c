#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateNormalOrFlipSummonResponse(Ov002Effect *effect) {
    unsigned short field = effect->event;

    if (field != 6 && field != 7) {
        return 0;
    } else {
        return 1;
    }
}
