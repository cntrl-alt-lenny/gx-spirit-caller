#include "../game/cell_animation.h"
#include "../game/scene2d.h"

void G2d_ApplyCellFrame(CellAnimation *sprite, int frame) {
    int valid = NNS_G2dSetAnimCtrlCurrentFrame(&sprite->control, frame);

    if (valid == 0) {
        return;
    }
    ApplyCurrentAnimResult_(sprite);
}
