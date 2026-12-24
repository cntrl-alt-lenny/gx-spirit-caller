/* Ov002_AiRepliesWithTheEyeOfTruth: returns 1 iff `data_ov002_022cf16c.phase > 1` (unsigned).
 *
 *     ldr r0, .L_02287630  ; data_ov002_022d016c (duel + 0x1000)
 *     ldr r0, [r0, #0xcf8]
 *     cmp r0, #0x1
 *     movhi r0, #0x1     ; higher (unsigned >)
 *     movls r0, #0x0
 *     bx  lr
 */
#include "game/ov002_duel.h"

int Ov002_AiRepliesWithTheEyeOfTruth(void) {
    return data_ov002_022cf16c.phase > 1;
}
