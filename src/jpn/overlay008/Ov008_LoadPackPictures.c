#include "../game/ov008_core.h"

/* Loads the pictures of the packs on the screen and of one more on each side. A pack is always in
 * the place row % LIST_SLOTS. */
void Ov008_LoadPackPictures(void) {
    u32 first = gOv008_PackList.first;
    int i;
    u16 count;
    u16 row;

    if (first == 0) {
        for (i = 0; i < COLUMNS + 1; i++) {
            Ov008_LoadPackPicture(i, i);
        }
        return;
    }
    {
        int rest;

        row = first - 1;
        rest = PACKS - row;
        if (rest > LIST_SLOTS) {
            rest = LIST_SLOTS;
        }
        count = rest;
    }
    for (i = 0; i < count; i++) {
        u16 slot = row % LIST_SLOTS;

        Ov008_LoadPackPicture(row, slot);
        row = row + 1;
    }
}
