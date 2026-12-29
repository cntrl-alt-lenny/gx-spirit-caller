#include "../game/ov008_core.h"

/* Loads the backgrounds of the lower screen, the pictures for its sprites and the first packs. */
void Ov008_LoadGraphics(void) {
    GraphicsLoadRequest load;
    int i;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathBgUe, 4, 0);
    load.layer = LAYER_BG3;
    load.tileOffset = 0x800;
    load.map = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 3;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathBgFrameOutExt, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.tileOffset = 0x2f00;
    load.map = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 0;
    load.extendedSlot = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    /* The same tiles again, for other parts of the picture. */
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathBgFrameOutAlt, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.tileOffset = 0x2f00;
    load.map = 0;
    load.keepTiles = 1;
    load.useExtendedPalette = 0;
    load.extendedSlot = 7;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathBgBackground, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0;
    load.paletteOffset = -1;
    load.useExtendedPalette = 0;
    load.map = 0;
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    /* Only the colours, which all packs share. */
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathPack01, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.keepTiles = 1;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjStockNumeric, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_STOCK_DIGITS);
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjNumUe, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_COUNT_DIGITS);
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjStockCursor, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_PACK_CURSOR);
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjSpackCursor, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_SMALL_PACK_CURSOR);
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjScardCursor, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_CARD_CURSOR);
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjNumDp, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_POINTS_DIGITS);
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    /* Colours of sprites: those of the digits and cursors, then those of the small cards. */
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathTanka, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.keepTiles = 1;
    load.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = Card_LoadSmallPicture(0);
    load.layer = LAYER_DB_OBJ;
    load.keepTiles = 1;
    load.useExtendedPalette = 1;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    for (i = 0; i < (gOv008_Shop.packCount > COLUMNS ? COLUMNS + 1 : gOv008_Shop.packCount); i++) {
        Ov008_LoadPackPicture(i, i);
    }
    Ov008_LoadSprites();
}
