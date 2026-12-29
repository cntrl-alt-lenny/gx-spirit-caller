#include "../game/scene2d.h"

extern void Memory_Free(void *block);

extern char gOv002_HandArrowsPath[];

void Ov002_LoadHandArrows(void) {
    GraphicsLoadRequest load;
    void *file = File_Load(gOv002_HandArrowsPath, 4, 0);

    GraphicsLoad_Init(&load);
    load.layer = LAYER_DB_OBJ;
    load.file = file;
    load.tileOffset = 0x400;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}
