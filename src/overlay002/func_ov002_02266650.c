/* func_ov002_02266650: returns 1 iff `data_ov002_022cf16c.lastTurnState == 6`.
 *
 *     ldr r0, .L_02266668  ; data_ov002_022d016c (duel + 0x1000)
 *     ldr r0, [r0, #0xd38]
 *     cmp r0, #0x6
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     bx  lr
 */
#include "game/ov002_duel.h"

int func_ov002_02266650(void) {
    return data_ov002_022cf16c.lastTurnState == 6;
}
