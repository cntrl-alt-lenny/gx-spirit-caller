#include "../game/ov006_core.h"

extern const char gOv006_PathPageSign[];        /* /Duel2D/page_LR */

int Ov006_LoadNextPageSign(PackInfo *info) {
    GraphicsLoadRequest load;
    void *file = File_Load(gOv006_PathPageSign, 4, 0);

    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_BG2;
    load.map = -1;                  /* only the tiles; Ov006_DrawPackInfo writes the map */
    load.tileOffset = 0x4140;
    load.paletteOffset = 3 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
    return 1;
}
