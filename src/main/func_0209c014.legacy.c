/* func_0209c014: similar shape to func_0209bff4 — calls
 * func_0209c280(p, 1) (return discarded), then
 * func_02090944(p). Style A.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     mov   r1, #0x1
 *     bl    func_0209c280
 *     mov   r0, r4
 *     bl    func_02090944
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern void func_0209c280(int lockId, int target);
extern int func_02090944(int lockId);

void func_0209c014(unsigned short lockId) {
    func_0209c280(lockId, 1);
    func_02090944(lockId);
}
