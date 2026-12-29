#include "../game/cell_animation.h"

struct CellAnimation;

void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence) {
    NNS_G2dBindAnimCtrl(animation, sequence);
    ApplyCurrentAnimResult_(animation);
}
