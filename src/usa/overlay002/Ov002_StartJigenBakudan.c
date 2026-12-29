#include "../game/ov002_effect.h"
#include "../game/ov002_leave_field.h"

/* Ov002_StartJigenBakudan: if (tag6 == 2) helper(bit0, fld5); return 1. */

int Ov002_StartJigenBakudan(Ov002Effect *self) {
    if (self->event == 2) {
        Ov002_TributeOwnSlot(self->player, self->slot);
    }
    return 1;
}
