/* Ov002_CanActivateOutsideBattlePhase: returns 1 iff `data_ov002_022cf16c.phase != 3`.
 *
 *     ldr r0, .L_021ff9c0  ; data_ov002_022d016c (duel + 0x1000)
 *     ldr r0, [r0, #0xcf8]
 *     cmp r0, #0x3
 *     movne r0, #0x1
 *     moveq r0, #0x0
 *     bx  lr
 */
#include "game/ov002_duel.h"

int Ov002_CanActivateOutsideBattlePhase(void) {
    return data_ov002_022cf16c.phase != 3;
}
