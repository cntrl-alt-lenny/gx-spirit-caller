#include "../game/ov002_animation.h"
/* Ov002_UpdateDuelStartDelay: small state machine over self's +0xc60 state
 * field and +0xc64 counter; state 2 resets +0xcc8/+0xc54 and returns 0
 * immediately, everything else falls to a shared counter++/return 1
 * tail. */
int Ov002_UpdateDuelStartDelay(Ov002Animation *self) {
    int state = self->step;

    switch (state) {
    case 0:
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 150) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    case 2:
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    default:
        break;
    }
    self->timer = self->timer + 1;
    return 1;
}
