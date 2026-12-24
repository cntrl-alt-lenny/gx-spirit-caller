#include "../game/ov008_core.h"

/* The row of the pack that a bought copy belongs to; the last row has the first copies. -1 if there
 * is no such copy. */
int Ov008_GetBoughtPack(int number) {
    int i;
    int first = gOv008_OpeningPage.count;

    for (i = 0; i < PACKS; i++) {
        int row = PACKS - 1 - i;

        if (Ov008_GetOrderedCount(row) != 0) {
            first -= Ov008_GetOrderedCount(row);
            if (number >= first) {
                return row;
            }
        }
    }
    return -1;
}
