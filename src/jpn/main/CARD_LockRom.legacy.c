/* CARD_LockRom: similar shape to CARD_UnlockRom — calls
 * CARDi_LockResource(p, 1) (return discarded), then
 * func_0209085c(p). Style A.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     mov   r1, #0x1
 *     bl    CARDi_LockResource
 *     mov   r0, r4
 *     bl    func_0209085c
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern void CARDi_LockResource(int lockId, int target);
extern int func_0209085c(int lockId);

void CARD_LockRom(unsigned short lockId) {
    CARDi_LockResource(lockId, 1);
    func_0209085c(lockId);
}
