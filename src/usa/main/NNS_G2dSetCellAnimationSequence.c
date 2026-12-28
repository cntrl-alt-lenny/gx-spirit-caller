extern int NNS_G2dBindAnimCtrl(void *x, const void *);
struct CellAnimation;
extern void ApplyCurrentAnimResult_(struct CellAnimation *anim);

void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence) {
    NNS_G2dBindAnimCtrl(animation, sequence);
    ApplyCurrentAnimResult_(animation);
}
