#include "../game/ov008_core.h"

/* After the list moved by `count` packs: loads the pictures that are new on that side. */
void Ov008_LoadScrolledPacks(int count, int right) {
    int i;

    if (right != 0) {
        for (count--; count >= 0; count--) {
            int column = COLUMNS - count;
            int first = gOv008_PackList.first;
            int slot = first % LIST_SLOTS + column;

            if (slot >= LIST_SLOTS) {
                slot -= LIST_SLOTS;
            }
            if (first + column < PACKS) {
                Ov008_LoadPackPicture(first + column, slot);
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            int first = gOv008_PackList.first;
            int slot = first % LIST_SLOTS - 1 + i;

            if (slot < 0) {
                slot += LIST_SLOTS;
            }
            if (slot >= LIST_SLOTS) {
                slot -= LIST_SLOTS;
            }
            if (first - 1 + i >= 0) {
                Ov008_LoadPackPicture(first - 1 + i, slot);
            }
        }
    }
}
