#include "ov004_wifi.h"

/* Steps 0x300 to 0x3ff of each display's sprite memory are for text. */
void Ov004_InitTiles(void) {
    int i;

    gOv004_Tiles = Ov004_AllocCleared(2 * sizeof(UiTileScreen), 4);
    for (i = 0; i < 2; i++) {
        gOv004_Tiles[i].pool = Ov004_CreateFilledPool(32, &gOv004_Tiles[i], sizeof(UiTiles));
        gOv004_Tiles[i].list = Ov004_CreateList();
        gOv004_Tiles[i].first.tile = 0x300;
        gOv004_Tiles[i].last.tile = 0x400;
        Ov004_AddFirstNode(gOv004_Tiles[i].list, &gOv004_Tiles[i].first);
        Ov004_AddLastNode(gOv004_Tiles[i].list, &gOv004_Tiles[i].last);
    }
}
