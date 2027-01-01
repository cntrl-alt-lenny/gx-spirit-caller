#include "game/ov002_animation.h"

/* Waits about 150 frames at the start of the duel. Returns 0 when done, else 1. */
int Ov002_UpdateDuelStartDelay(Ov002Animation *effects) {
    int step = effects->step;

    switch (step) {
    case 0:
        effects->step = 1;
        effects->timer = 0;
        break;
    case 1:
        if (effects->timer < 150) {
            break;
        }
        effects->step = 2;
        effects->timer = 0;
        break;
    case 2:
        effects->recovery = EFFECT_RECOVERY_TICKS;
        effects->mode = DUEL_EFFECT_NONE;
        return 0;
    default:
        break;
    }
    effects->timer = effects->timer + 1;
    return 1;
}
