/* Ov002_ResolveApplyKindFiveToFittingSlots: for each (player<2, slot<=4), if
 * Ov002_EffectStillFitsSlot gates open, dispatch func_ov002_021d5a08 with
 * (self->f0, 5, self->b0) as the extra payload. */
#include "ov002_core.h"

extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int func_ov002_021d5a08(struct Ov002Self *arg0, int arg1, int arg2,
                               u16 arg3, unsigned short arg4, unsigned short arg5);

int Ov002_ResolveApplyKindFiveToFittingSlots(struct Ov002Self *self) {
    int player;
    int slot;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov002_EffectStillFitsSlot((int)self, player, slot) != 0) {
                func_ov002_021d5a08(self, player, slot, self->f0, 5, self->b0);
            }
        }
    }
    return 0;
}
