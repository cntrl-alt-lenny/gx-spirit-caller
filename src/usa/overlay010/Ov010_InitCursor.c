#include "../game/ov010_core.h"

/* Animation 0 is the bar. Rows are 16 pixels high, and at first the whole screen is the area. */
void Ov010_InitCursor(Cursor *cursor, AnimationBank *animationBank, CellBank *cellBank) {
    NNS_G2dInitCellAnimation(&cursor->animation, NNS_G2dGetAnimSequenceByIdx(animationBank, 0),
            cellBank);
    NNS_G2dSetCellAnimationSpeed(&cursor->animation, FX(1));
    cursor->animation.control.active = 1;
    cursor->row = 0;
    cursor->rowHeight = 16;
    cursor->state = CURSOR_STILL;
    cursor->area.left = 0;
    cursor->area.top = 0;
    cursor->area.right = 256;
    cursor->area.bottom = 192;
    cursor->min = 0;
    cursor->max = 192 / cursor->rowHeight - 1;
}
