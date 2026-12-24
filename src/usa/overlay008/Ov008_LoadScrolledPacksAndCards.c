#include "../game/ov008_core.h"

/* After the opening page moved by `count` rows: loads the pictures that are new on that side. */
void Ov008_LoadScrolledPacksAndCards(int count, int down) {
    int slot, i, row;

    if (down) {
        for (i = count - 1; i >= 0; i--) {
            row = OPENING_ROWS - i;
            slot = gOv008_OpeningPage.first % OPENING_SLOTS + row;
            if (slot >= OPENING_SLOTS) {
                slot -= OPENING_SLOTS;
            }
            if (gOv008_OpeningPage.first + row < gOv008_OpeningPage.count) {
                Ov008_LoadSmallPackPicture(Ov008_GetBoughtPack(gOv008_OpeningPage.first + row),
                    slot);
                if (IS_OPENED(gOv008_OpeningPage.first + row)) {
                    Ov008_LoadCardPictures(gOv008_OpeningPage.first + row, slot);
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            slot = gOv008_OpeningPage.first % OPENING_SLOTS - 1 + i;
            if (slot < 0) {
                slot += OPENING_SLOTS;
            }
            if (slot >= OPENING_SLOTS) {
                slot -= OPENING_SLOTS;
            }
            if (gOv008_OpeningPage.first - 1 + i >= 0) {
                Ov008_LoadSmallPackPicture(Ov008_GetBoughtPack(gOv008_OpeningPage.first - 1 + i),
                    slot);
                if (IS_OPENED(gOv008_OpeningPage.first - 1 + i)) {
                    Ov008_LoadCardPictures(gOv008_OpeningPage.first - 1 + i, slot);
                }
            }
        }
    }
}
