#include "../game/scene2d.h"

extern int NNS_G2dSetAnimCtrlCurrentFrame(AnimationControl *controller, int frame);
extern void ApplyCurrentAnimResult_(CellAnimation *anim);

void G2d_ApplyCellFrame(CellAnimation *p, int arg1) {
    int r = NNS_G2dSetAnimCtrlCurrentFrame(&p->control, arg1);
    if (r == 0) return;
    ApplyCurrentAnimResult_(p);
}
