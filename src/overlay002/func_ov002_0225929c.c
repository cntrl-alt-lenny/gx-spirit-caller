/* func_ov002_0225929c: returns `selectionActive ? selectionKind : 0` (test-and-load
 * variant on the same struct rather than null-deref through a pointer).
 *
 *     ldr r0, .L_022592b4  ; data_ov002_022d016c (duel + 0x1000)
 *     ldr r1, [r0, #0xd4c]
 *     cmp r1, #0x0
 *     ldrne r0, [r0, #0xd48]
 *     moveq r0, #0x0
 *     bx  lr
 */
#include "game/ov002_duel.h"

int func_ov002_0225929c(int unused0) {
    return data_ov002_022cf16c.selectionActive ? data_ov002_022cf16c.selectionKind : 0;
}
