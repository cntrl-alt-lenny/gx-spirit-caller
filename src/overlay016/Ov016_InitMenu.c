#include "game/ov016_core.h"

/* Loads what all pages share: the backgrounds, and the map for the title on the upper screen. Then
 * comes the first page; the screens stay black until Ov016_UpdateMenu fades them in. */
int Ov016_InitMenu(FriendMenu *menu) {
    GraphicsLoadRequest load;
    u16 colours[16];
    u16 *map;
    u16 tile;
    int y, x;

    MIi_CpuClearFast(0, &gOv016_Menu, sizeof(gOv016_Menu));
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathTomodatiUeBg, 4, 0);
    load.layer = LAYER_BG3;
    load.tileOffset = 0x5c0;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    Palette_MakeGradient(colours, 0, 0x7fff);
    MIi_CpuCopyFast(colours, BG_PALETTE(2), PALETTE_SIZE);
    map = G2_GetBG0ScrPtr() + MAP_AT(10, 0);
    tile = 2;
    for (y = 0; y < 2; y++) {
        for (x = 0; x < SCREEN_TITLE_COLUMNS; x++) {
            map[x] = tile | MAP_PALETTE(2);
            tile++;
        }
        map += MAP_COLUMNS;
    }

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathTomodatiSitaBg, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.tileOffset = 0x40;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG3 | PLANE_OBJ);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG3 | PLANE_OBJ);
    Ov016_LoadMenuPage(menu);
    return 1;
}
