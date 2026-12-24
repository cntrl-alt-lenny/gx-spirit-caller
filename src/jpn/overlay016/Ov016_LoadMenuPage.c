#include "../game/ov016_core.h"

/* Builds the first page: title and help on the upper screen, the two choices on the lower one. */
int Ov016_LoadMenuPage(FriendMenu *menu) {
    char buffer[0x800];
    BackgroundLoad load;
    u16 colours[16];
    SpriteFiles files;
    char *tiles;
    char *text;
    u16 *map;
    int tile;
    int y, x;
    u32 planes;

    MIi_CpuClearFast(0, G2_GetBG0CharPtr() + 2 * TILE_SIZE, SCREEN_TITLE_COLUMNS * 2 * TILE_SIZE);
    func_02001cec(&data_02102bb0, SCREEN_TITLE_COLUMNS, 2);
    text = func_0202c06c(TEXT_FRIEND_MENU);
    tiles = G2_GetBG0CharPtr();
    func_0200506c(&data_02102bb0, text, tiles + 2 * TILE_SIZE,
        (SCREEN_TITLE_COLUMNS * 8 - func_02005488(func_0202c06c(TEXT_FRIEND_MENU), 12)) / 2 + 1,
        2, 12);

    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_TILES(1) | BG_MAP(3);
    func_0201d428(&load);
    load.file = func_02006bf0(gOv016_PathEnDescback, 4, 0);
    load.layer = LAYER_BG2;
    load.tileOffset = 0x1ec0;
    load.paletteOffset = 3 * PALETTE_SIZE;
    func_0201e564(&load);
    Task_Invoke(load.file);

    map = G2_GetBG1ScrPtr() + MAP_AT(1, 6);
    tile = HELP_TILE;
    MIi_CpuCopyFast(data_020b4634, BG_PALETTE(0), PALETTE_SIZE);
    for (y = 0; y < HELP_ROWS; y++) {
        for (x = 0; x < HELP_COLUMNS; x++) {
            map[x] = tile;
            tile = (u16)(tile + 1);
        }
        map += MAP_COLUMNS;
    }
    menu->shownChoice = -1;
    Ov016_DrawMenuHelp(menu);

    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1) | BG_MAP(5);
    func_0201d428(&load);
    load.file = func_02006bf0(gOv016_PathEnEntrance, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x5700;
    load.useExtendedPalette = 1;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.extendedSlot = 2;
    func_0201e564(&load);
    Task_Invoke(load.file);
    files = gOv016_EnSitaFiles;
    Ov016_LoadSprites(menu, &files);

    Ov016_DrawCentredSpriteText(CHECK_CODE_TILE, buffer, func_0202c06c(TEXT_CHECK_CODE), 0x800);
    Ov016_DrawCentredSpriteText(CHECK_ROSTER_TILE, buffer, func_0202c06c(TEXT_CHECK_ROSTER),
        0x800);
    Ov016_DrawCentredSpriteText(TITLE_TILE, buffer, func_0202c06c(TEXT_FRIEND_MENU), 0x600);
    func_02001ba8(colours, 0x44e1, 0x76f4);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(1), PALETTE_SIZE);
    func_02001ba8(colours, 0x44e1, 0x7f2a);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(2), PALETTE_SIZE);
    func_02001ba8(colours, 0x44e1, 0x7a8e);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(3), PALETTE_SIZE);

    planes = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT =
        (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG0 | PLANE_BG1 | PLANE_BG2);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG2 | PLANE_OBJ);
    return 1;
}
