#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

int CellAnimation_IsPlaying(CellAnimation *sprite) {
    return sprite->control.active;
}
