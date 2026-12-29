#include "../game/ov016_core.h"

#define TEXT_LABELS (TEXT_NAME - 10)    /* the code counts from 10 */
/* The labels of the two levels are longer outside Japan. */
#define LABEL_COLUMNS_JAPANESE 7
#define LABEL_COLUMNS 13

/* Writes the map for a text: its tiles in order, from the given one. */
static inline void showTiles(u16 *map, u16 tile, int width, int height) {
    int y, x;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            map[x] = tile;
            tile++;
        }
        map += MAP_COLUMNS;
    }
}

static inline void showLabel(u16 *map, u16 tile, int width, int height) {
    int y, x;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            map[x] = tile | MAP_PALETTE(1);
            tile++;
        }
        map += MAP_COLUMNS;
    }
}

/* Builds the upper screen of the roster: bars, labels, the maps for the texts, and the first
 * friend, still outside the screen. */
int Ov016_InitFriendInfo(FriendInfo *info) {
    Friend *friend = &gOv016_Friends[info->friend];
    GraphicsLoadRequest load;
    u16 colours[16];
    u16 *map;
    char *tiles;
    int x;
    char *text;
    u16 n;
    int i;
    int column, row;
    u16 labelTile;
    int k;
    int offset, message;
    u16 *labelMap;

    for (i = 0; i < PARTS; i++) {
        gOv016_FriendPalettes[i] = 0;
    }
    info->leaving = 0;

    /* The bars behind the name, the deck, the title and the levels. */
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_256_COLOURS | BG_TILES(1)
        | BG_MAP(3);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathNameBar, 4, 0);
    load.tileOffset = 0x1ec0;
    load.layer = LAYER_BG2;
    load.useExtendedPalette = 1;
    load.paletteOffset = 3 * EXTENDED_PALETTE_SIZE;
    load.extendedSlot = 2;
    load.x = 13;
    load.y = 3;
    GraphicsLoad_Run(&load);
    load.keepTiles = 1;
    load.extendedSlot = 7;
    load.y = 8;
    GraphicsLoad_Run(&load);
    load.y = 13;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathLevelBar, 4, 0);
    load.x = 17;
    load.layer = LAYER_BG2;
    load.tileOffset = 0x2b40;
    load.extendedSlot = 7;
    load.useExtendedPalette = 1;
    load.paletteOffset = 3 * EXTENDED_PALETTE_SIZE;
    load.y = 18;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    /* "Name", "Deck", "Title". */
    for (k = 0; k < 3; k++) {
        switch (k) {
        case 0:
            offset = MAP_AT(15, 3);
            message = 10;
            labelTile = INFO_LABELS_TILE;
            break;
        case 1:
            offset = MAP_AT(15, 8);
            message = 11;
            labelTile = INFO_LABELS_TILE + 12;
            break;
        case 2:
            offset = MAP_AT(15, 13);
            message = 12;
            labelTile = INFO_LABELS_TILE + 24;
            break;
        }
        labelMap = G2_GetBG1ScrPtr() + offset;
        Text_InitArea(&gTextState, 6, 2);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + labelTile * TILE_SIZE, 6 * 2 * TILE_SIZE);
        text = GameText_Get(message + TEXT_LABELS);
        Text_DrawWithOutline(&gTextState, text, G2_GetBG1CharPtr() + labelTile * TILE_SIZE, 2, 3, 10);
        n = labelTile;
        for (row = 0; row < 2; row++) {
            for (column = 0; column < 6; column++) {
                labelMap[column] = n | MAP_PALETTE(1);
                n++;
            }
            labelMap += MAP_COLUMNS;
        }
    }

    /* The two levels, each with its label. */
    if (gSave.language == LANGUAGE_JAPANESE) {
        map = G2_GetBG1ScrPtr() + MAP_AT(18, 18);
        Text_InitArea(&gTextState, LABEL_COLUMNS_JAPANESE, 2);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_LEVEL_LABEL_TILE * TILE_SIZE,
            LABEL_COLUMNS_JAPANESE * 2 * TILE_SIZE);
        text = GameText_Get(TEXT_SCHOOL_LEVEL);
        Text_DrawWithOutline(&gTextState, text, G2_GetBG1CharPtr() + INFO_LEVEL_LABEL_TILE * TILE_SIZE,
            4, 4, 10);
        n = INFO_LEVEL_LABEL_TILE;
        showLabel(map, n, LABEL_COLUMNS_JAPANESE, 2);
    } else {
        map = G2_GetBG1ScrPtr() + MAP_AT(13, 18);
        Text_InitArea(&gTextState, LABEL_COLUMNS, 2);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_LEVEL_LABEL_TILE * TILE_SIZE,
            LABEL_COLUMNS * 2 * TILE_SIZE);
        text = GameText_Get(TEXT_SCHOOL_LEVEL);
        tiles = G2_GetBG1CharPtr();
        x = 100 - Text_GetWidth(GameText_Get(TEXT_SCHOOL_LEVEL), 10);
        Text_DrawWithOutline(&gTextState, text, tiles + INFO_LEVEL_LABEL_TILE * TILE_SIZE, x, 4, 10);
        n = INFO_LEVEL_LABEL_TILE;
        showLabel(map, n, LABEL_COLUMNS, 2);
    }
    map = G2_GetBG1ScrPtr() + MAP_AT(26, 18);
    n = INFO_LEVEL_TILE;
    showTiles(map, n, INFO_LEVEL_COLUMNS, 2);
    if (gSave.language == LANGUAGE_JAPANESE) {
        map = G2_GetBG1ScrPtr() + MAP_AT(18, 20);
        Text_InitArea(&gTextState, LABEL_COLUMNS_JAPANESE, 2);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_WIFI_LABEL_TILE * TILE_SIZE,
            LABEL_COLUMNS_JAPANESE * 2 * TILE_SIZE);
        text = GameText_Get(TEXT_WIFI_LEVEL);
        Text_DrawWithOutline(&gTextState, text, G2_GetBG1CharPtr() + INFO_WIFI_LABEL_TILE * TILE_SIZE,
            4, 4, 10);
        n = INFO_WIFI_LABEL_TILE;
        showLabel(map, n, LABEL_COLUMNS_JAPANESE, 2);
    } else {
        map = G2_GetBG1ScrPtr() + MAP_AT(13, 20);
        Text_InitArea(&gTextState, LABEL_COLUMNS, 2);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_WIFI_LABEL_TILE * TILE_SIZE,
            LABEL_COLUMNS * 2 * TILE_SIZE);
        text = GameText_Get(TEXT_WIFI_LEVEL);
        tiles = G2_GetBG1CharPtr();
        x = 100 - Text_GetWidth(GameText_Get(TEXT_WIFI_LEVEL), 10);
        Text_DrawWithOutline(&gTextState, text, tiles + INFO_WIFI_LABEL_TILE * TILE_SIZE, x, 4, 10);
        n = INFO_WIFI_LABEL_TILE;
        showLabel(map, n, LABEL_COLUMNS, 2);
    }
    map = G2_GetBG1ScrPtr() + MAP_AT(26, 20);
    n = INFO_WIFI_TILE;
    showTiles(map, n, INFO_LEVEL_COLUMNS, 2);

    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x3ff, 0);
    MIi_CpuCopyFast(colours, BG_PALETTE(1), PALETTE_SIZE);

    map = G2_GetBG1ScrPtr() + MAP_AT(16, 5);
    n = INFO_NAME_TILE;
    showTiles(map, n, INFO_NAME_COLUMNS, 2);
    map = G2_GetBG1ScrPtr() + MAP_AT(13, 10);
    n = INFO_DECK_TILE;
    showTiles(map, n, INFO_COLUMNS, 2);
    map = G2_GetBG1ScrPtr() + MAP_AT(13, 15);
    n = INFO_TITLE_TILE;
    showTiles(map, n, INFO_COLUMNS, 2);

    Ov016_LoadFriendPictures(info, friend);
    Ov016_DrawFriendInfo(info, friend);
    info->x = -160;
    info->y = 96;
    info->spiritX = -216;
    info->spiritY = 64;
    {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT =
            (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG1 | PLANE_BG2 | PLANE_OBJ);
    }
    VBlank_SetCallback(Ov016_SendFriendPalettes);
    return 1;
}
