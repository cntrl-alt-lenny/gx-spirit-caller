#include "game/ov008_core.h"

/* Loads the backgrounds of the lower screen, the pictures for its sprites and the first packs. */
void Ov008_LoadGraphics(void) {
    BackgroundLoad load;
    int i;

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathBgUe, 4, 0);
    load.layer = LAYER_BG3;
    load.tileOffset = 0x800;
    load.map = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 3;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathBgFrameOutExt, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.tileOffset = 0x2f00;
    load.map = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 0;
    load.extendedSlot = 0;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    /* The same tiles again, for other parts of the picture. */
    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathBgFrameOutAlt, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.tileOffset = 0x2f00;
    load.map = 0;
    load.keepTiles = 1;
    load.useExtendedPalette = 0;
    load.extendedSlot = 7;
    load.paletteOffset = -1;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathBgBackground, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0;
    load.paletteOffset = -1;
    load.useExtendedPalette = 0;
    load.map = 0;
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    /* Only the colours, which all packs share. */
    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathPack01, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.keepTiles = 1;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathObjStockNumeric, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_STOCK_DIGITS);
    load.paletteOffset = 0;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathObjNumUe, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_COUNT_DIGITS);
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathObjStockCursor, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_PACK_CURSOR);
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathObjSpackCursor, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_SMALL_PACK_CURSOR);
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathObjScardCursor, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_CARD_CURSOR);
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathObjNumDp, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_POINTS_DIGITS);
    load.extendedSlot = 7;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    /* Colours of sprites: those of the digits and cursors, then those of the small cards. */
    func_0201d47c(&load);
    load.file = func_02006c0c(gOv008_PathTanka, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.keepTiles = 1;
    load.paletteOffset = PALETTE_SIZE;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    func_0201d47c(&load);
    load.file = func_0202be4c(0);
    load.layer = LAYER_DB_OBJ;
    load.keepTiles = 1;
    load.useExtendedPalette = 1;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    for (i = 0; i < (gOv008_Shop.packCount > COLUMNS ? COLUMNS + 1 : gOv008_Shop.packCount); i++) {
        Ov008_LoadPackPicture(i, i);
    }
    Ov008_LoadSprites();
}
