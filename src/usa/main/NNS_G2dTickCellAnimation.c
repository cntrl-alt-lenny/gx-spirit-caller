struct AnimationControl;
extern int NNS_G2dTickAnimCtrl(struct AnimationControl *control, int step);
struct CellAnimation;
extern void ApplyCurrentAnimResult_(struct CellAnimation *anim);

void NNS_G2dTickCellAnimation(void *animation, int step) {
    int r = NNS_G2dTickAnimCtrl(animation, step);

    if (r == 0) {
        return;
    }
    ApplyCurrentAnimResult_(animation);
}
