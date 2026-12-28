/* Ov002_SlotHasAttribute: helper-call + bit-test. Returns 1 iff bit `arg2`
 * of helper's result is set.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r2
 *     bl    Ov002_GetSlotAttributeMask
 *     mov   r1, #0x1
 *     and   r0, r0, r1, lsl r4
 *     cmp   r0, #0x0
 *     movle r1, #0x0
 *     mov   r0, r1
 *     ldmia sp!, {r4, pc}
 */

extern unsigned int Ov002_GetSlotAttributeMask(unsigned int a, unsigned int b);

int Ov002_SlotHasAttribute(int a, int b, int bit) {
    int v = Ov002_GetSlotAttributeMask(a, b);
    return (v & (1 << bit)) > 0;
}
