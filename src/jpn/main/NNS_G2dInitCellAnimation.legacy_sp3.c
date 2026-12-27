extern void NNSi_G2dSrtcInitControl(int *p, int x);
extern void NNS_G2dInitAnimCtrl(int *self);
extern void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence);

void NNS_G2dInitCellAnimation(int *animation, const void *sequence, const void *cellBank) {
    *(const void **)(animation + 12) = cellBank;
    animation[13] = -1;
    NNSi_G2dSrtcInitControl(animation + 14, 1);
    NNS_G2dInitAnimCtrl(animation);
    NNS_G2dSetCellAnimationSequence(animation, sequence);
}
