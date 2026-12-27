/* func_0206be28: 2-call composition preserving arg1 across the
 * first call. Style A epilogue (`pop {r4, lr}; bx lr`) → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r1
 *     bl    SOCLi_GetCtrlPipe
 *     mov   r1, r4
 *     bl    SOCLi_ExecCommandPacket
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern void *SOCLi_GetCtrlPipe(void *a);
extern int SOCLi_ExecCommandPacket(void *self, void *b);

int func_0206be28(void *a, void *b) {
    return SOCLi_ExecCommandPacket(SOCLi_GetCtrlPipe(a), b);
}
