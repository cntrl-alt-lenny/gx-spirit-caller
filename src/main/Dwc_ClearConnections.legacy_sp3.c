/* Dwc_ClearConnections: zero two regions via Fill32 — `gDwcConnectionSlots`
 * (128 bytes) and `gDwcConnectionInfos` (256 bytes). Style A push +
 * Style B pop = sp3 signature. Brief 042 verified byte-identical
 * via mwcc 1.2/sp3.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     ldr   r1, .L_02046824
 *     mov   r0, #0x0
 *     mov   r2, #0x80
 *     bl    Fill32
 *     ldr   r1, .L_02046828
 *     mov   r0, #0x0
 *     mov   r2, #0x100
 *     bl    Fill32
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 *  .L_02046824: .word gDwcConnectionSlots
 *  .L_02046828: .word gDwcConnectionInfos
 *
 * W-B unblock from brief 040 — was the original "ldmia {pc}
 * variant — sp2p3 emits {lr}+bx" wall (4 bytes over). sp3 emits
 * the {pc} variant directly.
 */

#include <nitro/mi.h>

extern struct Gt2Connection *gDwcConnectionSlots[32];
extern char gDwcConnectionInfos[];

void Dwc_ClearConnections(void) {
    Fill32(0, gDwcConnectionSlots, 0x80);
    Fill32(0, gDwcConnectionInfos, 0x100);
}
