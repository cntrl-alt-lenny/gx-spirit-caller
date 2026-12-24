#include "game/ov008_core.h"

/* Sets the upper screen up for the first pack and starts the script of its background. */
void Ov008_InitInfo(void) {
    BackgroundLoad load;
    void *file;

    MIi_CpuClearFast(0, gOv008_InfoPointer, sizeof(PackInfo));
    gOv008_InfoPointer->card = 0;
    gOv008_InfoPointer->pack = gOv008_Shop.packs[0].id;
    gOv008_InfoPointer->nameAreaWidth = 256;
    gOv008_InfoPointer->path[0] = 0;
    gOv008_InfoPointer->percent = gOv008_Shop.packs[0].percent;

    func_02021064();
    func_02021190(0, 1);
    func_020211b4(OBJECT_3D, 8);
    func_0200ad0c(8);
    func_0200f854(VRAM_A | VRAM_B, VRAM_E, 0x18000, 0, 0x3000);
    func_0202c948(LAYER_BG1, LAYER_BG2);

    /* The sign of Ov008_DrawNextPageSign. */
    file = func_02006c0c(gOv008_PathPageLr, 4, 0);
    func_0201d47c(&load);
    load.layer = LAYER_BG1;
    load.file = file;
    load.map = -1;
    load.tileOffset = SIGN_TILE_OFFSET;
    load.paletteOffset = PALETTE_SIZE * 4;
    func_0201e5b8(&load);
    Task_Invoke(file);

    gOv008_InfoPointer->background = func_020211c8(data_020f85d0);
    func_0202147c(gOv008_InfoPointer->background);
}
