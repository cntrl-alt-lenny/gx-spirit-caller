#include "../game/ov002_effect.h"

/* Ov002_ResolveMillOneOpponentCard: helper(1-bit0, 1, 1); return 0.
 *
 *   ldrh r0; mov r1, #1; mov r2, r1 (=1); lsl/lsr; rsb r0, r0, #1
 *   bl helper(1-bit0, 1, 1); mov r0, #0; pop
 */

extern void Ov002_SendDeckTopToGrave(int v, int one, int one2);

int Ov002_ResolveMillOneOpponentCard(Ov002Effect *self) {
    Ov002_SendDeckTopToGrave(1 - self->player, 1, 1);
    return 0;
}
