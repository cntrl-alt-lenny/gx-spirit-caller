#include "game/ov002_effect.h"

/* Ov002_CanActivateLevelUp: single-arg helper, bool-from-int.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    Ov002_CanSpecialSummon
 *     cmp   r0, #0
 *     movne r0, #1
 *     moveq r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + bool-coercion of helper return.
 */

extern int Ov002_CanSpecialSummon(int player);

int Ov002_CanActivateLevelUp(Ov002Effect *self) {
    return Ov002_CanSpecialSummon(self->player) != 0;
}
