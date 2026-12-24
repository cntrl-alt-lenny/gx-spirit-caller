/* Ov002_CanActivateAFeintPlan: returns 1 iff `data_ov002_022cf16c.phase <= 3` (unsigned).
 *
 *     ldr r0, .L_0220428c  ; data_ov002_022d016c (duel + 0x1000)
 *     ldr r0, [r0, #0xcf8]
 *     cmp r0, #0x3
 *     movls r0, #0x1     ; lower-or-same (unsigned <=)
 *     movhi r0, #0x0
 *     bx  lr
 */
#include "game/ov002_duel.h"

int Ov002_CanActivateAFeintPlan(void) {
    return data_ov002_022cf16c.phase <= 3;
}
