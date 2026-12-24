#include "../game/ov006_core.h"

int Ov006_SetPopupTextTiles(Popup *popup, int tile, int palette) {
    popup->textTile = tile;
    popup->textPalette = palette;
    return 1;
}
