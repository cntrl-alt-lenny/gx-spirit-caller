#include "../game/ov006_core.h"

extern char gOv006_PathModelBackground[]; /* /trunk/detail_base02 */

/* The picture behind the model, on BG1 of the main engine. */
int Ov006_LoadModelBackground(ModelView *view) {
    GraphicsLoadRequest load;
    void *file;

    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_TILES(0) | BG_MAP(13);
    file = File_Load(gOv006_PathModelBackground, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_BG1;
    load.map = 13 * MAP_SIZE;
    load.tileOffset = 0x66e0;
    load.paletteOffset = 15 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
    return 1;
}
