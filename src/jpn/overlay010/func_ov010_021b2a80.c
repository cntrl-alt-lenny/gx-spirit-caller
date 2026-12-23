/* func_ov010_021b2a80: dense 0..7 dispatcher. cmp r0,#7; addls pc,pc,r0,lsl#2
 * indexes 8 tail-calls (idx -> func), default returns 0. Each arm is
 *   bl func_N ; ldmia sp!,{r3,pc}  == `return func_N();`. The r3 save is the
 * 8-byte call-alignment push; the return value flows through r0.
 *
 *   stmdb sp!, {r3, lr}
 *   cmp   r0, #7
 *   addls pc, pc, r0, lsl #2
 *   b .L_2cc            ; default -> 0
 *   b .L_28c .L_294 .L_29c .L_2a4 .L_2ac .L_2b4 .L_2bc .L_2c4   ; idx 0..7
 */
#include <nitro/g2.h>

int func_ov010_021b2a80(int x) {
    switch (x) {
    case 0: return G2_GetBG0ScrPtr();
    case 1: return G2_GetBG1ScrPtr();
    case 2: return G2_GetBG2ScrPtr();
    case 3: return G2_GetBG3ScrPtr();
    case 4: return G2S_GetBG0ScrPtr();
    case 5: return G2S_GetBG1ScrPtr();
    case 6: return G2S_GetBG2ScrPtr();
    case 7: return G2S_GetBG3ScrPtr();
    default: return 0;
    }
}
