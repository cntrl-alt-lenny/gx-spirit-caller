#include "../game/cell_animation.h"
#include "../game/scene2d.h"

void G2d_RestartCellAnimation(CellAnimation *p) {
    /* The cell animation starts with its control. */
    NNS_G2dResetAnimCtrlState(&p->control);
    p->control.active = 1;
    ApplyCurrentAnimResult_(p);
}
