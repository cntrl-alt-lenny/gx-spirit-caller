#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"

/* Ov002_CanActivateDamageOrHandSummon: tag6 bitfield + helper-tail. */

int Ov002_CanActivateDamageOrHandSummon(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xf) {
        return 1;
    }
    return Ov002_CanActivateWithHandAndSummonPermission(self, arg);
}
