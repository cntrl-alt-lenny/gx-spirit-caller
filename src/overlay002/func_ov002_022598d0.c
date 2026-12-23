/* func_ov002_022598d0: clear `selectionKind`, then store `arg + 0xd` to `selectedAction`.
 *
 *     ldr r1, .L_022598e8  ; data_ov002_022d016c (duel + 0x1000)
 *     mov r2, #0x0
 *     str r2, [r1, #0xd48]
 *     add r0, r0, #0xd
 *     str r0, [r1, #0xd64]
 *     bx  lr
 */
#include "game/ov002_duel.h"

void func_ov002_022598d0(int arg) {
    data_ov002_022cf16c.selectionKind = 0;
    data_ov002_022cf16c.selectedAction = arg + 0xd;
}
