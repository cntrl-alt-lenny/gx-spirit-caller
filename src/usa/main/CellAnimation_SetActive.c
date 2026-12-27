#include "../game/sprite_list.h"

void CellAnimation_SetActive(CellAnimation *sprite, int active) {
    sprite->control.active = active;
}
