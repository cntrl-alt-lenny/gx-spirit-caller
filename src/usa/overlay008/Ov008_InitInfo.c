#include "../game/ov008_core.h"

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

    func_02021010();
    func_0202113c(0, 1);
    func_02021160(OBJECT_3D, 8);
    func_0200acf0(8);
    func_0200f838(VRAM_A | VRAM_B, VRAM_E, 0x18000, 0, 0x3000);
    func_0202c8f4(LAYER_BG1, LAYER_BG2);

    /* The sign of Ov008_DrawNextPageSign. */
    file = func_02006bf0(gOv008_PathPageLr, 4, 0);
    func_0201d428(&load);
    load.layer = LAYER_BG1;
    load.file = file;
    load.map = -1;
    load.tileOffset = SIGN_TILE_OFFSET;
    load.paletteOffset = PALETTE_SIZE * 4;
    func_0201e564(&load);
    Task_Invoke(file);

    gOv008_InfoPointer->background = func_02021174(data_020f84f0);
    func_02021428(gOv008_InfoPointer->background);
}
