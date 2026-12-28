#include "../game/ov002_effect.h"

/* Ov002_StartGatherYourMind: helper(bit0, f0, 1, 0); return 1.
 *
 *   ldrh r3 (f2 raw); ldrh r1 (f0); mov r2, #1; lsl/lsr → bit0; mov r3, #0
 *   bl helper(bit0, f0, 1, 0); mov r0, #1; pop
 */

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_StartGatherYourMind(Ov002Effect *self) {
    Ov002_AddPlayerEffect(self->player, self->id, 1, 0);
    return 1;
}
