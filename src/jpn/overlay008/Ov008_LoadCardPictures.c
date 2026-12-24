#include "../game/ov008_core.h"

/* Loads the small pictures of the five cards of a copy. */
void Ov008_LoadCardPictures(int number, int slot) {
    BackgroundLoad load;
    int i = 0;
    u16 *cards = gOv008_OpeningPage.cards + number * CARDS_IN_PACK;

    do {
        int card = cards[i];

        func_0201d428(&load);
        load.file = func_0202bdf8(card);
        load.layer = LAYER_DB_OBJ;
        load.tileOffset = TILES(((slot * CARDS_IN_PACK + i) << 3) + TILE_CARDS);
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
        func_0201e564(&load);
        Task_Invoke(load.file);
        i++;
    } while (i < CARDS_IN_PACK);
}
