#include "../game/ov006_strings.h"
#include "../game/ov006_core.h"

/* The small pictures for the rows with names. */
int Ov006_LoadListIcons(ListPage *page) {
    GraphicsLoadRequest load;
    char *file;

    file = File_Load(gOv006_PathInfoIcons, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_BG3;
    load.map = -1;
    load.tileOffset = TILE_ATTACK * TILE_SIZE;
    load.paletteOffset = PALETTE_ICONS * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(file);

    file = File_Load(gOv006_PathInfoNumbers, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_BG3;
    load.map = -1;
    load.tileOffset = TILE_DIGITS * TILE_SIZE;
    load.paletteOffset = PALETTE_DIGITS * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(file);

    file = File_Load(gOv006_PathInfoLimits, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_BG3;
    load.map = -1;
    load.tileOffset = TILE_LIMITS * TILE_SIZE;
    load.paletteOffset = PALETTE_LIMITS * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(file);

    return 1;
}
