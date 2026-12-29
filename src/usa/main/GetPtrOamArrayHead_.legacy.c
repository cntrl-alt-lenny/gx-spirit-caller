#include "../game/cell_animation.h"
#include "../game/library_objects.h"

/* The end of the cells of a cell bank, where their OBJ data starts. */
int GetPtrOamArrayHead_(G2dCellBank *bank) {
    if (bank->flags & G2D_CELL_BANK_BOUNDS) {
        return (int)bank->cells + bank->cellCount * 16;
    } else {
        return (int)bank->cells + bank->cellCount * 8;
    }
}
