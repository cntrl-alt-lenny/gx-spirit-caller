#include "../game/ov002_effect.h"
#include "../game/ov002_start_effect.h"

/* Ov002_StartOptionalHandSummonExceptDamage: tag6 bitfield + helper-tail. */

int Ov002_StartOptionalHandSummonExceptDamage(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xf) {
        return 1;
    }
    return Ov002_StartOptionalSummonFromHand(self, arg);
}
