#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

u32 CellAnimation_GetFrame(CellAnimation *sprite) {
    return NNS_G2dGetAnimCtrlCurrentFrame(&sprite->control);
}
