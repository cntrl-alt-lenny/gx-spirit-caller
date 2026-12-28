#include "../game/ov002_effect.h"

/* Ov002_CanActivateWhileUnequipped: helper(bit0, fld5) == 0xffff. */

extern int Ov002_GetEquippedSlot(int player, int slot);

int Ov002_CanActivateWhileUnequipped(Ov002Effect *self) {
    return Ov002_GetEquippedSlot(self->player, self->slot) == 0xffff;
}
