#include "../game/sprite_list.h"

CellAnimation *CellAnimation_Alloc(int count) {
    return Task_PostLocked(count * sizeof(CellAnimation), 4, 0);
}
