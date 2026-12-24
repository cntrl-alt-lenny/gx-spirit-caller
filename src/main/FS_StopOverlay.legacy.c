/* FS_StopOverlay: side-effect call returning constant 1. Style A.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    FS_EndOverlay
 *     mov   r0, #0x1
 *     add   sp, sp, #0x4
 *     ldmia sp!, {lr}
 *     bx    lr
 */

extern void FS_EndOverlay(int x);

int FS_StopOverlay(int x) {
    FS_EndOverlay(x);
    return 1;
}
