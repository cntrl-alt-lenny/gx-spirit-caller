#include "../game/sprite_list.h"

/* Select the frame and update the current cell. */
extern void func_0207fc20(CellAnimation *sprite, int frame);

void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame) {
    func_0207fc20(sprite, frame);
}
