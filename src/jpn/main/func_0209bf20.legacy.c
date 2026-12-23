/* func_0209bf20: similar shape to func_0209bf00 — calls
 * func_0209c18c(p, 1) (return discarded), then
 * func_0209085c(p). Style A.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     mov   r1, #0x1
 *     bl    func_0209c18c
 *     mov   r0, r4
 *     bl    func_0209085c
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern void func_0209c18c(int lockId, int target);
extern int func_0209085c(int lockId);

void func_0209bf20(unsigned short lockId) {
    func_0209c18c(lockId, 1);
    func_0209085c(lockId);
}
