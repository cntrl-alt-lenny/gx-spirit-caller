/* func_0207fce8: call + store + call. Calls NNS_G2dResetAnimCtrlState(p),
 * then stores 1 to p->f_8, then calls ApplyCurrentAnimResult_(p).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    NNS_G2dResetAnimCtrlState
 *     mov   r1, #0x1
 *     mov   r0, r4
 *     str   r1, [r4, #0x8]
 *     bl    ApplyCurrentAnimResult_
 *     ldmia sp!, {r4, pc}
 */

extern int NNS_G2dResetAnimCtrlState(void *p);
extern int ApplyCurrentAnimResult_(void *p);

typedef struct {
    char _pad[0x8];
    int  f_8;
} state_0207fce8_t;

int func_0207fce8(state_0207fce8_t *p) {
    NNS_G2dResetAnimCtrlState(p);
    p->f_8 = 1;
    return ApplyCurrentAnimResult_(p);
}
