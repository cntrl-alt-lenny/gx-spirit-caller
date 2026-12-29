#include "../game/ov008_core.h"

/* Loads the small picture of a pack to one of the OPENING_SLOTS places. */
void Ov008_LoadSmallPackPicture(int row, int slot) {
    GraphicsLoadRequest load;
    char path[32];

    if (gSharedState.version == 0) {
        OS_SPrintf(path, gOv008_PathSmallPackJapanese, gOv008_Shop.packs[row].id);
    } else {
        OS_SPrintf(path, gOv008_PathSmallPack, gOv008_Shop.packs[row].id);
    }
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES((slot * 12) + TILE_SMALL_PACKS);
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}
