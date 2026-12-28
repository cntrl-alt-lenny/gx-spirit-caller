#include "../game/ov002_board.h"
#include "../game/scene2d.h"

extern void *Card_LoadSmallPicture(int id);
extern int GraphicsLoad_Init(BackgroundLoad *load);
extern int GraphicsLoad_Run(BackgroundLoad *load);
extern void Task_Invoke(void *block);

/* Loads the small picture of a card (0: the card back) into a tile slot of the sub engine's
 * sprites. Returns the tile offset. */
int Ov002_LoadSmallCardTiles(Ov002SmallCardCache *cache, int tileSlot, int cardId) {
    BackgroundLoad load;
    void *file = Card_LoadSmallPicture(cardId);
    int tileOffset;

    GraphicsLoad_Init(&load);
    load.layer = LAYER_DB_OBJ;
    tileOffset = (tileSlot << 10) + SMALL_CARD_BACK;
    load.file = file;
    load.tileOffset = tileOffset;
    load.useExtendedPalette = 1;
    load.paletteOffset = (cardId != 0) ? -1 : 0;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
    return tileOffset;
}
