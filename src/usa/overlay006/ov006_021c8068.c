#include "../game/ov006_core.h"

int Ov006_SetPopupWindowTiles(Popup *popup, int tile, int palette) {
    popup->windowTile = tile;
    popup->windowPalette = palette;
    return 1;
}
