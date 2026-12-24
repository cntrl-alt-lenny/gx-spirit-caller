#include "../game/ov006_core.h"

int Ov006_SetDialogTextTiles(Dialog *dialog, int tile, int palette) {
    dialog->textTile = tile;
    dialog->textPalette = palette;
    return 1;
}
