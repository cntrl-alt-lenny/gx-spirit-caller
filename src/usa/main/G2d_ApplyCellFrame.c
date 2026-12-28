#include "../game/scene2d.h"

extern int NNS_G2dSetAnimCtrlCurrentFrame(AnimationControl *controller, int frame);
extern void ApplyCurrentAnimResult_(CellAnimation *anim);

void G2d_ApplyCellFrame(CellAnimation *sprite, int frame) {
    int valid = NNS_G2dSetAnimCtrlCurrentFrame(&sprite->control, frame);

    if (valid == 0) {
        return;
    }
    ApplyCurrentAnimResult_(sprite);
}
