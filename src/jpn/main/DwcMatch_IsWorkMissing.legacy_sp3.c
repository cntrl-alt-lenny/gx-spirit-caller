/* DwcMatch_IsWorkMissing: bool-not. Returns `DwcMatch_GetWork(x) == 0`.
 * sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    DwcMatch_GetWork
 *     cmp   r0, #0x0
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern void *DwcMatch_GetWork(void);

int DwcMatch_IsWorkMissing(int x) {
    return DwcMatch_GetWork() == 0;
}
