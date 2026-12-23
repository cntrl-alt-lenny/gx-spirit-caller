/* func_ov002_022028ac: returns 1 iff `data_ov002_022cf16c.phase == 2`.
 *
 *     ldr r0, .L_022028c4  ; data_ov002_022d016c (duel + 0x1000)
 *     ldr r0, [r0, #0xcf8]
 *     cmp r0, #0x2
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     bx  lr
 */
#include "game/ov002_duel.h"

int func_ov002_022028ac(void) {
    return data_ov002_022cf16c.phase == 2;
}
