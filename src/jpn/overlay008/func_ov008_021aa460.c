#include "../game/ov008_core.h"

/* How many copies of a pack the player has ordered. */
int Ov008_GetOrderedCount(int row) {
    int low = Ov008_CountBits(gOv008_Shop.packs[row].ordered[0]);
    int high = Ov008_CountBits(gOv008_Shop.packs[row].ordered[1]);

    return low + high;
}
