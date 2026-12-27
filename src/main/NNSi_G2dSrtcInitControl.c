extern void NNSi_G2dSrtcSetInitialValue(int *self);

void NNSi_G2dSrtcInitControl(int *p, int x) {
    *p = x;
    NNSi_G2dSrtcSetInitialValue(p);
}
