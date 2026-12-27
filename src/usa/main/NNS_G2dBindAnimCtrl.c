extern int NNS_G2dResetAnimCtrlState(void *p);

int NNS_G2dBindAnimCtrl(void *p, const void *b) {
    *(const void **)((char *)p + 0x18) = b;
    return NNS_G2dResetAnimCtrlState(p);
}
