extern int NNS_G2dBindAnimCtrl(void *x, const void *);
extern void ApplyCurrentAnimResult_(void *x);

void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence) {
    NNS_G2dBindAnimCtrl(animation, sequence);
    ApplyCurrentAnimResult_(animation);
}
