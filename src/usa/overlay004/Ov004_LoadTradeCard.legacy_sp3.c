#include "../game/ov004_core.h"

/* The small picture of a card; slots 0 to 9 are the player's, 10 to 19 the opponent's. */
void Ov004_LoadTradeCard(int slot, int card) {
    GraphicsLoadRequest picture;
    void *file = Card_LoadSmallPicture(card);

    GraphicsLoad_Init(&picture);
    picture.layer = LAYER_DB_OBJ;
    picture.tileOffset = slot * 0x400 + TRADE_CARD_PICTURES;
    picture.useExtendedPalette = 1;
    picture.file = file;
    picture.paletteOffset = card != 0 ? -1 : 0x400;
    GraphicsLoad_Run(&picture);
    Task_Invoke(file);
}
