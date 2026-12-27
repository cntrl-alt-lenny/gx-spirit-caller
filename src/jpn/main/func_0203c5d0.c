/* func_0203c5d0: null-guarded offset call into func_0203c594
 * with arg + 0x94.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x94
 *     bl    func_0203c594
 *     ldmia sp!, {r3, pc}
 */

extern void func_0203c594(void *obj, int target, unsigned short frames);

void func_0203c5d0(char *p, int arg1, unsigned short arg2) {
    if (p == 0) return;
    func_0203c594(p + 0x94, arg1, arg2);
}
