/* func_0203c5e8: twin of func_0203c5d0 with offset 0x88.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x88
 *     bl    func_0203c594
 *     ldmia sp!, {r3, pc}
 */

extern void func_0203c594(void *obj, int target, unsigned short frames);

void func_0203c5e8(char *p, int arg1, unsigned short arg2) {
    if (p == 0) return;
    func_0203c594(p + 0x88, arg1, arg2);
}
