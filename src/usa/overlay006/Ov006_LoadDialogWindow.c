#include "../game/ov006_core.h"

extern char gOv006_PathDialog[];                /* /Common/dialog_base01 */

int Ov006_LoadDialogWindow(Dialog *dialog) {
    GraphicsLoadRequest load;
    void *file = File_Load(gOv006_PathDialog, 4, 0);

    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_BG1;
    load.map = -1;                  /* Ov006_DrawDialogWindow writes it */
    load.tileOffset = dialog->windowTile * TILE_SIZE;
    load.paletteOffset = dialog->windowPalette * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
    return 1;
}
