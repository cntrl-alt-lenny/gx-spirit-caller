#include "../game/sprite_list.h"

/* Select the frame and update the current cell. */
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);

void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame) {
    G2d_ApplyCellFrame(sprite, frame);
}
