#include "../game/ov008_core.h"

/* The number of a bought copy among those of the same pack, or -1. */
int Ov008_GetBoughtCopy(int number) {
    int i;
    int first = gOv008_OpeningPage.count;

    for (i = 0; i < PACKS; i++) {
        int row = PACKS - 1 - i;

        if (Ov008_GetOrderedCount(row) != 0) {
            first -= Ov008_GetOrderedCount(row);
            if (number >= first) {
                return number - first;
            }
        }
    }
    return -1;
}
