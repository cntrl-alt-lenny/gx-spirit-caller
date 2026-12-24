#include "../game/ov008_core.h"

/* Loads all pictures of the rows on the screen and of one more on each side. */
void Ov008_LoadPacksAndCards(void) {
    u16 number, slot;
    int count, i, rest;

    if (gOv008_OpeningPage.first == 0) {
        for (i = 0; i < OPENING_ROWS + 1; i++) {
            Ov008_LoadSmallPackPicture(Ov008_GetBoughtPack(i), i);
            if (IS_OPENED(i)) {
                Ov008_LoadCardPictures(i, i);
            }
        }
    } else {
        number = gOv008_OpeningPage.first - 1;
        rest = gOv008_OpeningPage.count - number;
        if (rest > OPENING_SLOTS) {
            rest = OPENING_SLOTS;
        }
        count = (u16)rest;
        i = 0;
        while (i < count) {
            slot = number % OPENING_SLOTS;
            Ov008_LoadSmallPackPicture(Ov008_GetBoughtPack(number), slot);
            if (IS_OPENED(number)) {
                Ov008_LoadCardPictures(number, slot);
            }
            number++;
            i++;
        }
    }
}
