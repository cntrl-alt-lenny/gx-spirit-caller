/* func_ov002_0229e844: calls func_ov002_0229d32c twice — once
 * with arg, once with arg+0x14.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_ov002_0229d32c
 *     add   r0, r4, #0x14
 *     bl    func_ov002_0229d32c
 *     ldmia sp!, {r4, pc}
 */

extern void func_ov002_0229d32c(void *p);

void func_ov002_0229e844(char *p) {
    func_ov002_0229d32c(p);
    func_ov002_0229d32c(p + 0x14);
}
