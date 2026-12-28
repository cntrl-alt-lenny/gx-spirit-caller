#include "../game/ov002_effect.h"

/* Ov002_CanActivateWithSpellCounters: int n = helper(bit0, fld5); self->targets[2] = n; return n >
 * 0. */

extern int Ov002_GetSlotSpellCounterCount(int bit, int fld);

int Ov002_CanActivateWithSpellCounters(Ov002Effect *self) {
    int n = Ov002_GetSlotSpellCounterCount(self->player, self->slot);
    self->targets[2] = (unsigned short)n;
    return n > 0;
}
