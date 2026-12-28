/* Ov002_CanActivateMultiply: C-39d — multi-call re-read with early-return + literal arg.
 *
 * Orig shape (76 B, 19 ARM insns + 1 pool word):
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
 * Same natural-source recipe as Ov002_CanActivateNeedleCeiling but with
 * two DIFFERENT helpers and a pool-loaded literal arg. mwcc 2.0 emits
 * the re-read of `self->f2.bit0` across the helper1 call without any
 * CSE-defeat idiom in the source.
 *
 * The 0x14f8 literal stays in the function's pool — mwcc materialises
 * it via `ldr rN, [pc, #imm]`.
 *
 * See `Ov002_CanActivateNeedleCeiling.c` for the recipe rationale.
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
