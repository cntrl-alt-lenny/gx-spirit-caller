/* func_0209bf00: 2-call composition. func_02090840(p) (discard);
 * func_0209c0e8(p, 1). Style A epilogue → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_02090840
 *     mov   r0, r4
 *     mov   r1, #0x1
 *     bl    func_0209c0e8
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern int func_02090840(int lockId);
extern void func_0209c0e8(int lockId, int target);

void func_0209bf00(unsigned short lockId) {
    func_02090840(lockId);
    func_0209c0e8(lockId, 1);
}
