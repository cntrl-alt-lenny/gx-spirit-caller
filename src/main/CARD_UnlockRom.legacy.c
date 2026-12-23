/* CARD_UnlockRom: 2-call composition. func_02090928(p) (discard);
 * CARDi_UnlockResource(p, 1). Style A epilogue → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_02090928
 *     mov   r0, r4
 *     mov   r1, #0x1
 *     bl    CARDi_UnlockResource
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern int func_02090928(int lockId);
extern void CARDi_UnlockResource(int lockId, int target);

void CARD_UnlockRom(unsigned short lockId) {
    func_02090928(lockId);
    CARDi_UnlockResource(lockId, 1);
}
