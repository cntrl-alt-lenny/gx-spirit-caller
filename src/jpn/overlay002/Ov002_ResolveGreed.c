#include "../game/ov002_effect.h"

/* Ov002_ResolveGreed: helper1(self); helper2(bit0, fld5, f0, 1); return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl helper1(self)
 *   ldrh r0 (f2); ldrh r2 (f0); mov r3, #1
 *   lsl ip, r0, #31; lsl r1, r0, #26; lsr r0; lsr r1
 *   bl helper2(bit0, fld5, f0, 1)
 *   mov r0, #0; pop
 */

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_ResolveGreed(Ov002Effect *self, Ov002Effect *arg1) {
    Ov002_ResolveLifePointChanges(self, arg1);
    Ov002_QueueRemoveSlotEffect(self->player, self->slot, self->id, 1);
    return 0;
}
