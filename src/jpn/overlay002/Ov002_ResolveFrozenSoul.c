#include "../game/ov002_effect.h"

/* Ov002_ResolveFrozenSoul: helper(1-bit0, f0, 5, 0); return 0.
 *
 *   ldrh r3 (f2); ldrh r1 (f0); mov r2, #5; lsl/lsr; rsb → 1-bit0; mov r3, #0
 *   bl helper(1-bit0, f0, 5, 0); mov r0, #0; pop
 */

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveFrozenSoul(Ov002Effect *self) {
    Ov002_AddPlayerEffect(1 - self->player, self->id, 5, 0);
    return 0;
}
