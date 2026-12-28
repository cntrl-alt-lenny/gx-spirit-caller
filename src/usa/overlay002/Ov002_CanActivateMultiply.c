#include "../game/ov002_effect.h"

/* Orig shape (76 B, 19 ARM insns + 1 pool word):
 *
 *     push  {r4, lr}
 *     mov   r4, r0
 *     ldrh  r0, [r4, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31                   ; bit0
 *     bl    Ov002_CanSpecialSummon           ; helper1(bit0)
 *     cmp   r0, #0
 *     moveq r0, #0
 *     popeq {r4, pc}                      ; early-return 0
 *     ldrh  r0, [r4, #2]                 ; RE-READ
 *     ldr   r1, [pc, #24]                 ; pool: literal 0x14f8
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31                   ; bit0
 *     bl    Ov002_IsSummonTypeAndAttributeAllowed           ; helper2(bit0, 0x14f8)
 *     cmp   r0, #0
 *     movne r0, #1
 *     moveq r0, #0
 *     pop   {r4, pc}
 *     .word 0x000014f8
 *
 * The 0x14f8 literal stays in the function's pool — mwcc materialises
 * it via `ldr rN, [pc, #imm]`.
 */

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateMultiply(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    return Ov002_IsSummonTypeAndAttributeAllowed(self->player, 0x14f8) != 0;
}
