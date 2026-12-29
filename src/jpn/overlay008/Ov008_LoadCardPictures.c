#include "../game/ov008_core.h"

/* Loads the small pictures of the five cards of a copy. */
void Ov008_LoadCardPictures(int number, int slot) {
    GraphicsLoadRequest load;
    int i = 0;
    u16 *cards = gOv008_OpeningPage.cards + number * CARDS_IN_PACK;

    do {
        int card = cards[i];

        GraphicsLoad_Init(&load);
        load.file = Card_LoadSmallPicture(card);
        load.layer = LAYER_DB_OBJ;
        load.tileOffset = TILES(((slot * CARDS_IN_PACK + i) << 3) + TILE_CARDS);
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        i++;
    } while (i < CARDS_IN_PACK);
}
