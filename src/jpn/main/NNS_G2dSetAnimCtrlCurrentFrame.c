/* NNS_G2dSetAnimCtrlCurrentFrame: call + conditional clear. If SetAnimCtrlCurrentFrameImpl_(p)
 * returns non-zero, clear p->f_c. Style B (predicated movne/strne
 * for the conditional).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    SetAnimCtrlCurrentFrameImpl_
 *     cmp   r0, #0x0
 *     movne r1, #0x0
 *     strne r1, [r4, #0xc]
 *     ldmia sp!, {r4, pc}
 */

extern int SetAnimCtrlCurrentFrameImpl_(void *p, int);

typedef struct {
    char  _pad[0xc];
    int   f_c;
} state_0207e910_t;

int NNS_G2dSetAnimCtrlCurrentFrame(state_0207e910_t *p, int arg1) {
    int r = SetAnimCtrlCurrentFrameImpl_(p, arg1);
    if (r != 0) {
        p->f_c = 0;
    }
    return r;
}
