/* func_ov002_02259834: clear selectionKind and selectedAction
 * of data_ov002_022cf16c (the pool holds data_ov002_022d016c, 0x1000 further on).
 *
 *     ldr r0, .L_02259848
 *     mov r1, #0x0
 *     str r1, [r0, #0xd48]
 *     str r1, [r0, #0xd64]
 *     bx  lr
 *  .L_02259848: .word data_ov002_022d016c
 */
#include "game/ov002_duel.h"

void func_ov002_02259834(void) {
    data_ov002_022cf16c.selectionKind = 0;
    data_ov002_022cf16c.selectedAction = 0;
}
