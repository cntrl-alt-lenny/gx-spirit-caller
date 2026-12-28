#include "../game/ov002_effect.h"

/* Ov002_ResolveDiscardOneOwnCard: helper(bit0, 1, 0, 0); return 0.
 *
 *   ldrh r0; mov r2, #0; mov r3, r2 (=0); lsl/lsr → bit0; mov r1, #1
 *   bl helper(bit0, 1, 0, 0); mov r0, #0; pop
 */

extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

int Ov002_ResolveDiscardOneOwnCard(Ov002Effect *self) {
    Ov002_RequestDiscard(self->player, 1, 0, 0);
    return 0;
}
