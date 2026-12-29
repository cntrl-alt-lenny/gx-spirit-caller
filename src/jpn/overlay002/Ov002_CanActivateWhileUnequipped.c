#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

/* Ov002_CanActivateWhileUnequipped: helper(bit0, fld5) == 0xffff. */

int Ov002_CanActivateWhileUnequipped(Ov002Effect *self) {
    return Ov002_GetEquippedSlot(self->player, self->slot) == 0xffff;
}
