#include "game/ov002_effect.h"

/* Ov002_CanActivateWithOpposingZoneOrStandby: C-39 — early-return 1 if the 6-bit field at
 * bits 6-11 equals 2; else return helper(self, 1 - bit0) != 0.
 *
 *     push  {r3, lr}
 *     ldrh  r1, [r0, #0x2]
 *     lsl   r2, r1, #0x14 ; lsr r2, r2, #0x1a    ; bits 6-11
 *     cmp   r2, #0x2 ; moveq r0, #0x1 ; popeq {r3, pc}
 *     lsl   r1, r1, #0x1f ; lsr r1, r1, #0x1f ; rsb r1, r1, #0x1   ; 1 - bit0
 *     bl    Ov002_CountFreeMonsterZonesFor
 *     cmp   r0, #0x0 ; movne r0, #0x1 ; moveq r0, #0x0
 *     pop   {r3, pc}
 */

typedef unsigned short u16;

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateWithOpposingZoneOrStandby(Ov002Effect *self) {
    if (self->event == 2) return 1;
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->player) != 0;
}
