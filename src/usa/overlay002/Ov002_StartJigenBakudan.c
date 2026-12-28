#include "../game/ov002_effect.h"

/* Ov002_StartJigenBakudan: if (tag6 == 2) helper(bit0, fld5); return 1. */

extern void Ov002_TributeOwnSlot(int bit, int fld);

int Ov002_StartJigenBakudan(Ov002Effect *self) {
    if (self->event == 2) {
        Ov002_TributeOwnSlot(self->player, self->slot);
    }
    return 1;
}
