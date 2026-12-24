/* Ov002_IsTargetPicked: guarded constant return. Combined-AND form per
 * wave-19's lesson — share the trailing `mov #0; bx lr` between the
 * first branch and the fall-through.
 *
 *     ldr   r0, .L_0225941c           ; data_022d016c
 *     ldr   r1, [r0, #0xd50]
 *     cmp   r1, #0x0
 *     beq   .L_02259414
 *     ldr   r0, [r0, #0xd64]
 *     cmp   r0, #0xb
 *     moveq r0, #0x1
 *     bxeq  lr
 *  .L_02259414:
 *     mov   r0, #0x0
 *     bx    lr
 */
#include "game/ov002_duel.h"

int Ov002_IsTargetPicked(void) {
    if (data_ov002_022cf16c.selectionDone != 0 && data_ov002_022cf16c.selectedAction == 0xb) return 1;
    return 0;
}
