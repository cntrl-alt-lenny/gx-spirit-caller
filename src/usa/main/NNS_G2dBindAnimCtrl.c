/* NNS_G2dBindAnimCtrl: thunk — `p->f_18 = b; tail-call NNS_G2dResetAnimCtrlState(p, b)`. */

extern int NNS_G2dResetAnimCtrlState(void *p, int b);

int NNS_G2dBindAnimCtrl(void *p, int b) {
    *(int *)((char *)p + 0x18) = b;
    return NNS_G2dResetAnimCtrlState(p, b);
}
