#include "../game/scene2d.h"
extern int NNS_G2dTickAnimCtrl(struct AnimationControl *control, int step);
struct CellAnimation;
extern void ApplyCurrentAnimResult_(struct CellAnimation *anim);

void NNS_G2dTickCellAnimation(CellAnimation *animation, int step) {
    int r = NNS_G2dTickAnimCtrl(&animation->control, step);

    if (r == 0) {
        return;
    }
    ApplyCurrentAnimResult_(animation);
}
