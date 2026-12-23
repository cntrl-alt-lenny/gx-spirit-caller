/* func_0209bff4: 2-call composition. func_02090928(p) (discard);
 * func_0209c1dc(p, 1). Style A epilogue → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_02090928
 *     mov   r0, r4
 *     mov   r1, #0x1
 *     bl    func_0209c1dc
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern int func_02090928(int lockId);
extern void func_0209c1dc(int lockId, int target);

void func_0209bff4(unsigned short lockId) {
    func_02090928(lockId);
    func_0209c1dc(lockId, 1);
}
