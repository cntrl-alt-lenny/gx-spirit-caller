/* Ov002_LacksPlayerEffect1A1B: helper-call + bool-inverse. Returns 1 iff helper
 * returns 0.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r2, .L_021c9e10           ; 0x1a1b
 *     mov   r1, #0xb
 *     bl    Ov002_SlotHasEffect
 *     cmp   r0, #0x0
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_SlotHasEffect(int a, int b, int c);

int Ov002_LacksPlayerEffect1A1B(int arg) {
    return Ov002_SlotHasEffect(arg, 0xb, 0x1a1b) == 0;
}
