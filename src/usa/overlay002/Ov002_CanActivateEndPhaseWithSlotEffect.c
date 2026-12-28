#include "../game/ov002_effect.h"

/* Ov002_CanActivateEndPhaseWithSlotEffect: tag6 bitfield + helper-tail. */

extern int Ov002_CanActivateWithSourceSlotEffect(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateEndPhaseWithSlotEffect(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != 5) return 1;
    return Ov002_CanActivateWithSourceSlotEffect(self, arg);
}
