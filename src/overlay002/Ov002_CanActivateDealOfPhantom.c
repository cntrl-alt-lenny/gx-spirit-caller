#include "game/ov002_effect.h"

/* Ov002_CanActivateDealOfPhantom: single-arg helper, signed-gt bool.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    Ov002_CountMonstersInGrave
 *     cmp   r0, #0
 *     movgt r0, #1                   ; signed: result > 0 → 1
 *     movle r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + signed-gt bool (helper() > 0).
 */

extern int Ov002_CountMonstersInGrave(int player);

int Ov002_CanActivateDealOfPhantom(Ov002Effect *self) {
    return Ov002_CountMonstersInGrave(self->player) > 0;
}
