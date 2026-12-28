#include "../game/scene2d.h"

extern int NNS_G2dResetAnimCtrlState(AnimationControl *control);
extern void ApplyCurrentAnimResult_(CellAnimation *p);

void G2d_RestartCellAnimation(CellAnimation *p) {
    /* The cell animation starts with its control. */
    NNS_G2dResetAnimCtrlState(&p->control);
    p->control.active = 1;
    ApplyCurrentAnimResult_(p);
}
