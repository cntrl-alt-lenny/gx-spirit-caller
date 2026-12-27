#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalLifePointCost(Ov002Effect *effect, int previous);

int Ov002_StartOptionalBattleLossPayment(Ov002Effect *effect, int previous) {
    if (effect->event != 0x16) {
        return 1;
    }
    return Ov002_StartOptionalLifePointCost(effect, previous);
}
