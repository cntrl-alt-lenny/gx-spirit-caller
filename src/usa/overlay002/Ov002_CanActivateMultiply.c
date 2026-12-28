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

struct Func02200378F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func02200378Self {
    unsigned short pad0;
    struct Func02200378F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateMultiply(struct Func02200378Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0) return 0;
    return Ov002_IsSummonTypeAndAttributeAllowed(self->f2.bit0, 0x14f8) != 0;
}
