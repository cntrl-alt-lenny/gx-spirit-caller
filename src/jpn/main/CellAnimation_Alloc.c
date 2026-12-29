#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

CellAnimation *CellAnimation_Alloc(int count) {
    return Memory_AllocForGroup(count * sizeof(CellAnimation), 4, 0);
}
