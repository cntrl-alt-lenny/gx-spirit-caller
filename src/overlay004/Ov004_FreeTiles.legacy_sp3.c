#include "ov004_wifi.h"

void Ov004_FreeTiles(UiTiles *tiles) {
    int display = UI_BOTTOM;

    Ov004_RemoveNode(tiles);
    if ((char *)tiles >= (char *)&gOv004_Tiles[1]) {
        display = UI_TOP;
    }
    Ov004_ReturnToPool(gOv004_Tiles[display].pool, tiles);
}
