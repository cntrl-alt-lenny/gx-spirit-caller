#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

/* Select the frame and update the current cell. */

void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame) {
    G2d_ApplyCellFrame(sprite, frame);
}
