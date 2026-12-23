/* func_ov011_021cc18c: free two handles held in the ov011 state struct.
 * Calls NNS_G2dTickCellAnimation(handle, 0x1000) on the +0x114 and +0x118 fields.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, =data_ov011_021d3f20
 *     mov   r1, #0x1000
 *     ldr   r0, [r0, #0x114]
 *     bl    NNS_G2dTickCellAnimation
 *     ldr   r0, =data_ov011_021d3f20
 *     mov   r1, #0x1000
 *     ldr   r0, [r0, #0x118]
 *     bl    NNS_G2dTickCellAnimation
 *     ldmia sp!, {r3, pc}
 */

extern char data_ov011_021d3f20[];
extern void NNS_G2dTickCellAnimation(int handle, int flags);

void func_ov011_021cc18c(void) {
    NNS_G2dTickCellAnimation(*(int *)(data_ov011_021d3f20 + 0x114), 0x1000);
    NNS_G2dTickCellAnimation(*(int *)(data_ov011_021d3f20 + 0x118), 0x1000);
}
