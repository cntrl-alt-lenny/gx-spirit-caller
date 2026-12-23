#include "../game/ov017_core.h"

/* The function hides the constant from the compiler. */
static inline char *GetSubObjTiles(void) {
    return (char *)SUB_OBJ_TILES;
}

/* Builds the lower screen: backgrounds, sprites, the characters of the play time, the status. */
int Ov017_InitMenu(ClosetMenu *menu) {
    BackgroundLoad load;
    SpriteFiles files;
    int text;
    char *tiles;
    u8 *characters;
    int i;
    u32 planes;

    func_0201d428(&load);
    load.file = func_02006bf0(gOv017_PathClosetUebg, 4, 0);
    load.tileOffset = 0x1b00;
    load.layer = LAYER_BG3;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    func_0201e564(&load);
    Task_Invoke(load.file);
    func_0201d428(&load);
    load.file = func_02006bf0(gOv017_PathClosetSitabg, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.tileOffset = 0x40;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    func_0201e564(&load);
    Task_Invoke(load.file);
    /* Only the tiles; Ov017_OpenList shows them. */
    func_0201d428(&load);
    load.file = func_02006bf0(gOv017_PathMenuBar, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x880;
    load.extendedSlot = 7;
    load.map = -1;
    func_0201e564(&load);
    Task_Invoke(load.file);

    files = gOv017_PdaSpriteFiles;
    func_0201e78c();
    func_0201ef3c(&menu->sprites.animationBank, &menu->sprites.cellBank, menu->sprites.sprites, 0,
        0, ENGINE_SUB, &files, 1, EXTENDED_PALETTE_SIZE, menu->sprites.files);

    tiles = GetSubObjTiles() + (TIME_TILE << 7);
    characters = gOv017_TimeCharacters;
    for (i = 0; i < 11; i++) {
        int isColon;

        text = characters[i];  /* a string of one character */
        func_02001cec(&data_02102bb0, 2, 2);
        isColon = i >= 10;
        func_0200506c(&data_02102bb0, (char *)&text, tiles + i * 4 * TILE_SIZE, isColon + 2,
            2 - isColon, 12);
    }
    MIi_CpuCopyFast(data_020b4634, DB_OBJ_PALETTE(1), PALETTE_SIZE);
    func_0201d428(&load);
    load.file = func_02006bf0(gOv017_PathTimeIcon, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TIME_ICON_TILE << 7;
    load.paletteOffset = 6 * PALETTE_SIZE;
    func_0201e564(&load);
    Task_Invoke(load.file);

    planes = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG3 | PLANE_OBJ);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG3 | PLANE_OBJ);
    Ov017_ShowStatus(menu);
    return 1;
}
