#include "../game/ov008_core.h"

/* Loads the picture of a pack to one of the LIST_SLOTS places. */
void Ov008_LoadPackPicture(int row, int slot) {
    GraphicsLoadRequest load;
    char path[32];
    u16 pack = gOv008_Shop.packs[row].id;

    if (pack == 0) {
        return;
    }
    if (gSharedState.version == 0) {
        OS_SPrintf(path, gOv008_PathPackJapanese, pack);
    } else {
        OS_SPrintf(path, gOv008_PathPack, pack);
    }
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES((slot << 4) + TILE_PACKS);
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}
