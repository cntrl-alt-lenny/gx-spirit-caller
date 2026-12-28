#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_GraveCount[];

int Ov002_CanActivateWithRequiredGraveCount(Ov002Effect *effect) {
    int threshold = 1;

    if (effect->id == EXCHANGE_OF_THE_SPIRIT) {
        goto is_f0;
    }
    if (effect->id == BLASTING_THE_RUINS) {
        threshold = 0x1e;
    }
    goto merge;
is_f0:
    threshold = 0xf;
merge: {
    unsigned value = *(unsigned *)(gOv002_Duel_GraveCount + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    return value >= (unsigned)threshold;
}
}
