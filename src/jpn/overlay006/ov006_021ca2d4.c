#include "../game/ov006_core.h"

int Ov006_SetDialogWindowTiles(Dialog *dialog, int tile, int palette) {
    dialog->windowTile = tile;
    dialog->windowPalette = palette;
    return 1;
}
