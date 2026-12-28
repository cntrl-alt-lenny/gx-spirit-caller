#include "game/ov002_effect.h"

/* Ov002_CanActivateDestinyBoard: single-arg helper, signed-ge bool.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    Ov002_FindFreeSpellZone
 *     cmp   r0, #0
 *     movge r0, #1                   ; signed: result >= 0 → 1
 *     movlt r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + signed-ge bool (helper() >= 0).
 */

extern int Ov002_FindFreeSpellZone(int self);

int Ov002_CanActivateDestinyBoard(Ov002Effect *self) {
    return Ov002_FindFreeSpellZone(self->player) >= 0;
}
