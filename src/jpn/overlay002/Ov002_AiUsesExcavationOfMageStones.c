/* Orig shape (76 B, 19 ARM insns + 2 pool words):
 *
 *     push  {r4, lr}
 *     mov   r4, r0                    ; self
 *     ldrh  r0, [r4, #2]              ; first read
 *     ldr   r1, [pc, #60]             ; pool: literal T1 = 0x1181
 *     lsl/lsr #31                      ; bit0
 *     bl    Ov002_CountInHand       ; helper(bit0, T1)
 *     cmp   r0, #0
 *     bne   .L_first_true              ; first call truthy → return 1
 *     ldrh  r0, [r4, #2]              ; RE-READ self->f2.bit0
 *     ldr   r1, [pc, #36]             ; pool: literal T2 = 0x179a
 *     lsl/lsr #31                      ; bit0
 *     bl    Ov002_CountInHand       ; helper(bit0, T2)
 *     cmp   r0, #0
 *     beq   .L_both_false              ; second call falsy → return 0
 *   .L_first_true:
 *     mov   r0, #1
 *     pop   {r4, pc}
 *   .L_both_false:
 *     mov   r0, #0
 *     pop   {r4, pc}
 *     .word 0x00001181
 *     .word 0x0000179a
 */

struct Func02295284F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func02295284Self {
    unsigned short pad0;
    struct Func02295284F2 f2;
};

extern int Ov002_CountInHand(unsigned int bit, int t);

int Ov002_AiUsesExcavationOfMageStones(struct Func02295284Self *self) {
    return Ov002_CountInHand(self->f2.bit0, 0x1181) ||
           Ov002_CountInHand(self->f2.bit0, 0x179a);
}
