#include "../game/ov002_effect.h"

/* Ov002_CanActivateArmoredGlass: returns 1 iff bits 26..31 of halfword at +0x2 equal 0x18.
 *
 *     ldrh r0, [r0, #0x2]
 *     mov  r0, r0, lsl #0x14
 *     mov  r0, r0, lsr #0x1a
 *     cmp  r0, #0x18
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     bx   lr
 */

int Ov002_CanActivateArmoredGlass(Ov002Effect *p) {
    return (((unsigned int)p->locationFlags << 20) >> 26) == 0x18;
}
