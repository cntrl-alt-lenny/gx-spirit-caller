#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

u16 CellAnimation_GetFrameCount(CellAnimation *sprite) {
    return sprite->control.sequence->frameCount;
}
