#include "game/ov009_core.h"

/* Clears the display and loads the graphics of the upper screen. */
int Ov009_InitDisplay(Display *display) {
    BackgroundLoad load;
    SpriteFiles files;

    MIi_CpuClearFast(0, &gOv009_Display, sizeof(Display));
    display->timer = 0;
    display->card = 0;
    display->path[0] = 0;
    display->script = 0;
    func_0202c948(1, 2);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv009_PathBgUe, 4, 0);
    load.layer = LAYER_BG3;
    load.useExtendedPalette = 1;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv009_PathCursorUe, 4, 0);
    load.layer = LAYER_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0;
    load.paletteOffset = 4 * PALETTE_SIZE;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    files = gOv009_DisplayFiles;
    func_0201e7e0();
    func_0201ef90(&display->animationBank, &display->cellBank, &display->animation, 0xc00, 0,
        VRAM_2D_MAIN, &files, 0, 4 * PALETTE_SIZE, display->files);
    return 1;
}
