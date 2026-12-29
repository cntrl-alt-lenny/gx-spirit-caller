#include "../game/ov016_core.h"

/* Builds the first page: title and help on the upper screen, the two choices on the lower one. */
int Ov016_LoadMenuPage(FriendMenu *menu) {
    char buffer[0x800];
    GraphicsLoadRequest load;
    u16 colours[16];
    SpriteFiles files;
    char *tiles;
    char *text;
    u16 *map;
    int tile;
    int y, x;
    u32 planes;

    MIi_CpuClearFast(0, G2_GetBG0CharPtr() + 2 * TILE_SIZE, SCREEN_TITLE_COLUMNS * 2 * TILE_SIZE);
    Text_InitArea(&gTextState, SCREEN_TITLE_COLUMNS, 2);
    text = GameText_Get(TEXT_FRIEND_MENU);
    tiles = G2_GetBG0CharPtr();
    Text_DrawWithOutline(&gTextState, text, tiles + 2 * TILE_SIZE,
        (SCREEN_TITLE_COLUMNS * 8 - Text_GetWidth(GameText_Get(TEXT_FRIEND_MENU), 12)) / 2 + 1,
        2, 12);

    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_TILES(1) | BG_MAP(3);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathEnDescback, 4, 0);
    load.layer = LAYER_BG2;
    load.tileOffset = 0x1ec0;
    load.paletteOffset = 3 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    map = G2_GetBG1ScrPtr() + MAP_AT(1, 6);
    tile = HELP_TILE;
    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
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
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathEnEntrance, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x5700;
    load.useExtendedPalette = 1;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.extendedSlot = 2;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    files = gOv016_EnSitaFiles;
    Ov016_LoadSprites(menu, &files);

    Ov016_DrawCentredSpriteText(CHECK_CODE_TILE, buffer, GameText_Get(TEXT_CHECK_CODE), 0x800);
    Ov016_DrawCentredSpriteText(CHECK_ROSTER_TILE, buffer, GameText_Get(TEXT_CHECK_ROSTER),
        0x800);
    Ov016_DrawCentredSpriteText(TITLE_TILE, buffer, GameText_Get(TEXT_FRIEND_MENU), 0x600);
    Palette_MakeGradient(colours, 0x44e1, 0x76f4);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(1), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x44e1, 0x7f2a);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(2), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x44e1, 0x7a8e);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(3), PALETTE_SIZE);

    planes = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT =
        (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG0 | PLANE_BG1 | PLANE_BG2);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG2 | PLANE_OBJ);
    return 1;
}
