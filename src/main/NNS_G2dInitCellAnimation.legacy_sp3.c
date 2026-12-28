struct G2dSrtControl;
extern void NNSi_G2dSrtcInitControl(struct G2dSrtControl *control, int type);
extern void NNS_G2dInitAnimCtrl(int *self);
extern void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence);

void NNS_G2dInitCellAnimation(int *animation, const void *sequence, const void *cellBank) {
    *(const void **)(animation + 12) = cellBank;
    animation[13] = -1;
    /* From word 14 on the cell animation is its SRT control. */
    NNSi_G2dSrtcInitControl((struct G2dSrtControl *)(animation + 14), 1);
    NNS_G2dInitAnimCtrl(animation);
    NNS_G2dSetCellAnimationSequence(animation, sequence);
}
