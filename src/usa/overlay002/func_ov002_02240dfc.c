/* stmdb sp!, {r3, lr}
 *     cmp   r2, #0x5
 *     movge r0, #0x0
 *     ldmgeia sp!, {r3, pc}
 *     bl    func_ov002_022017dc
 *     ldmia sp!, {r3, pc}
 */

extern int func_ov002_022017dc(int a, int b, int c);

int func_ov002_02240dfc(int a, int b, int c) {
    if (c >= 5) return 0;
    return func_ov002_022017dc(a, b, c);
}
