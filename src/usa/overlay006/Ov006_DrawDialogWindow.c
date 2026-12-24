#include "../game/ov006_core.h"

/* The window is made of nine tiles: corners, sides and the middle. */
int Ov006_DrawDialogWindow(Dialog *dialog) {
    int x;
    int y;

    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE);
    for (y = 0; y < dialog->height; y++) {
        for (x = 0; x < dialog->width; x++) {
            int tile;

            if (y == 0) {
                tile = x == 0 ? 0 : x == dialog->width - 1 ? 2 : 1;
            } else if (y == dialog->height - 1) {
                tile = x == 0 ? 6 : x == dialog->width - 1 ? 8 : 7;
            } else {
                tile = x == 0 ? 3 : x == dialog->width - 1 ? 5 : 4;
            }
            ((u16 (*)[MAP_COLUMNS])G2S_GetBG1ScrPtr())[y][x] =
                (dialog->windowTile + tile) | MAP_PALETTE(dialog->windowPalette);
        }
    }
    return 1;
}
