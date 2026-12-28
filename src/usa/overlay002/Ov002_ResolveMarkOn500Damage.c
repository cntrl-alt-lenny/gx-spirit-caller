/* Ov002_ResolveMarkOn500Damage: if-then form with 2-helper chain.
 *
 * Orig (0x44):
 *   push {r4, lr}; mov r4, r0
 *   ldrh r1; mov r2, #500; lsl/lsr → bit0; rsb → !bit0
 *   bl helper1(self, !bit0, 500)
 *   cmp #0; beq .fail
 *   ldrh r1 (f0); mov r0, #0; mov r3, r0; mov r2, #1
 *   bl helper2(0, f0, 1, 0)
 *   mov r0, #0; pop
 *   .fail: mov r0, #0; pop
 */

#include "../game/ov002_effect.h"

extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveMarkOn500Damage(Ov002Effect *self) {
    if (Ov002_DealEffectDamage(self, 1 - self->player, 500)) {
        Ov002_AddPlayerEffect(0, self->id, 1, 0);
    }
    return 0;
}
