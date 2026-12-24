#include "game/ov008_core.h"

/* Loads the small picture of a pack to one of the OPENING_SLOTS places. */
void Ov008_LoadSmallPackPicture(int row, int slot) {
    BackgroundLoad load;
    char path[32];

    if (data_021040ac.version == 0) {
        OS_SPrintf(path, gOv008_PathSmallPackJapanese, gOv008_Shop.packs[row].id);
    } else {
        OS_SPrintf(path, gOv008_PathSmallPack, gOv008_Shop.packs[row].id);
    }
    func_0201d47c(&load);
    load.file = func_02006c0c(path, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES((slot * 12) + TILE_SMALL_PACKS);
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);
}
