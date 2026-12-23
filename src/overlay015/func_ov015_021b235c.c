/* func_ov015_021b235c: family f83d4ff8 sibling of ov010_021b235c (same
 * address, overlapping overlay). Identical shape, same cross-overlay
 * global + helper.
 *
 *     push  {r4, lr}
 *     ldr   r1, .L_021b2388      ; .word data_ov015_021b5d4c
 *     mov   r4, r0
 *     mov   r0, #0x0
 *     mov   r2, #0xa4
 *     bl    Fill32               ; Fill32(0, data_ov015_021b5d4c, 0xa4)
 *     mov   r0, r4
 *     bl    Ov005_ClearScrollBar
 *     mov   r0, #0x0
 *     str   r0, [r4, #0x0]
 *     pop   {r4, pc}
 */

#include <nitro/mi.h>

extern char data_ov015_021b5d4c[];
extern void Ov005_ClearScrollBar(void *self);

void func_ov015_021b235c(int *self) {
    Fill32(0, data_ov015_021b5d4c, 0xa4);
    Ov005_ClearScrollBar(self);
    *self = 0;
}
