#include "game/sprite_list.h"

/* Select the frame and update the current cell. */
extern void func_0207fd08(CellAnimation *sprite, int frame);

void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame) {
    func_0207fd08(sprite, frame);
}
