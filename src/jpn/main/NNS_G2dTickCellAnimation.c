#include "../game/cell_animation.h"
#include "../game/scene2d.h"
struct CellAnimation;

void NNS_G2dTickCellAnimation(CellAnimation *animation, int step) {
    int r = NNS_G2dTickAnimCtrl(&animation->control, step);

    if (r == 0) {
        return;
    }
    ApplyCurrentAnimResult_(animation);
}
