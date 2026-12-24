/* SysWork_RemoveMapMark: clear bit (n-1) in state[0x8fc] — 1-indexed bit flag clear.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    GetSystemWork
 *     sub   r1, r4, #0x1           ; bit index = n - 1
 *     mov   r2, #0x1
 *     mvn   r1, r2, lsl r1         ; r1 = ~(1 << (n-1))
 *     ldr   r2, [r0, #0x8fc]
 *     and   r1, r2, r1             ; slot &= ~(1 << (n-1))
 *     str   r1, [r0, #0x8fc]
 *     ldmia sp!, {r4, pc}
 */

extern char *GetSystemWork(void);

void SysWork_RemoveMapMark(int n) {
    int *slot = (int *)(GetSystemWork() + 0x8fc);
    *slot &= ~(1 << (n - 1));
}
