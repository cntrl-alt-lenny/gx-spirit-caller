#include "../game/ov002_effect.h"

/* Ov002_CanActivateDamageOrHandSummon: tag6 bitfield + helper-tail. */

extern int Ov002_CanActivateWithHandAndSummonPermission(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateDamageOrHandSummon(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xf) return 1;
    return Ov002_CanActivateWithHandAndSummonPermission(self, arg);
}
