extern void NNSi_G2dSrtcInitControl(int *p, int x);
extern void NNS_G2dInitAnimCtrl(int *self);
extern void NNS_G2dSetCellAnimationSequence(int *a, void *b);

void NNS_G2dInitCellAnimation(int *a, void *b, int c)
{
    a[12] = c;
    a[13] = -1;
    NNSi_G2dSrtcInitControl(a + 14, 1);
    NNS_G2dInitAnimCtrl(a);
    NNS_G2dSetCellAnimationSequence(a, b);
}
