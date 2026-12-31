/* Before the points and the spirit's name are drawn, 16 * 7 of their 17 * 7 tiles are cleared. The
 * last 7 tiles of the bottom row keep what they had. The European version clears them all. */
#include "../game/ov017_core.h"

/* The four texts of the status, on BG1: rows of tiles that follow each other. */
#define TOP_LABELS_TILE 0xb0
#define BOTTOM_LABELS_TILE 0xf6
#define TOP_VALUES_TILE 0x186
#define BOTTOM_VALUES_TILE 0x1fd
#define LABEL_COLUMNS 10
#define TOP_VALUE_COLUMNS 17
#define BOTTOM_VALUE_COLUMNS 16
#define TOP_ROWS 7
#define BOTTOM_ROWS 9

/* Draws the status: points, spirit, and the two levels with what is missing to the next one. When
 * there is a new title, opens a dialog instead. */
void Ov017_ShowStatus(ClosetMenu *unused0) {
    GraphicsLoadRequest load;
    char buffer[0x20];
    u16 colours[16];
    int y, x;
    u16 *map;
    u16 tile;
    u32 value;
    char *tiles;
    char *text;

    if (gSave.newTitle) {
        /* The code only matches with a pointer, here and below. */
        volatile u16 *bg1 = &REG_DB_BG1CNT;

        *bg1 = (*bg1 & BGCNT_KEEP) | BG_HEIGHT_512 | BG_MAP(28);
        REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_MAP(26);
        *bg1 = (*bg1 & ~BGCNT_PRIORITY) | 2;
        REG_DB_BG0CNT &= ~BGCNT_PRIORITY;
        Ov017_OpenDialog(&gOv017_Dialog, DIALOG_OK, GameText_Get(TEXT_NEW_TITLE));
        return;
    }
    {
        volatile u16 *bg2 = &REG_DB_BG2CNT;
        volatile u16 *bg1 = &REG_DB_BG1CNT;

        *bg2 = (*bg2 & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(30);
        *bg1 = (*bg1 & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(29);
        *bg1 = (*bg1 & ~BGCNT_PRIORITY) | 1;
    }

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv017_PathClosetSitaAlpha, 4, 0);
    load.tileOffset = 0x40;
    load.layer = LAYER_DB_BG2;
    load.useExtendedPalette = 0;
    load.paletteOffset = 0;
    load.x = 2;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG2, PLANE_BG3, 15, 4);

    /* The labels. */
    {
        u16 *map;
        u16 tile;
        int row, column;

        map = G2S_GetBG1ScrPtr() + MAP_AT(3, 1);
        tile = TOP_LABELS_TILE;
        MIi_CpuClearFast(0, Vram_GetSubBg1TileBase() + TOP_LABELS_TILE * TILE_SIZE,
            LABEL_COLUMNS * TOP_ROWS * TILE_SIZE);
        Text_InitArea(&gTextState, LABEL_COLUMNS, TOP_ROWS);
        for (row = 0; row < TOP_ROWS; row++) {
            for (column = 0; column < LABEL_COLUMNS; column++) {
                map[column] = tile | MAP_PALETTE(2);
                tile++;
            }
            map += MAP_COLUMNS;
        }
    }
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_YOUR_DP),
        Vram_GetSubBg1TileBase() + TOP_LABELS_TILE * TILE_SIZE, 2, 2, 12);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_SPIRIT),
        Vram_GetSubBg1TileBase() + TOP_LABELS_TILE * TILE_SIZE, 2, 26, 12);
    {
        u16 *map;
        int row, tile, column;

        map = G2S_GetBG1ScrPtr() + MAP_AT(3, 8);
        tile = BOTTOM_LABELS_TILE;
        /* Twice as much as the labels need. */
        MIi_CpuClearFast(0, Vram_GetSubBg1TileBase() + BOTTOM_LABELS_TILE * TILE_SIZE, 0x1200);
        Text_InitArea(&gTextState, LABEL_COLUMNS, BOTTOM_ROWS);
        for (row = 0; row < BOTTOM_ROWS; row++) {
            for (column = 0; column < LABEL_COLUMNS; column++) {
                map[column] = tile | MAP_PALETTE(2);
                tile = (u16)(tile + 1);
            }
            map += MAP_COLUMNS;
        }
    }
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_SCHOOL_LEVEL),
        Vram_GetSubBg1TileBase() + BOTTOM_LABELS_TILE * TILE_SIZE, 2, 2, 12);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_NEXT_LEVEL),
        Vram_GetSubBg1TileBase() + BOTTOM_LABELS_TILE * TILE_SIZE, 2, 18, 12);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_WIFI_LEVEL),
        Vram_GetSubBg1TileBase() + BOTTOM_LABELS_TILE * TILE_SIZE, 2, 42, 12);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_NEXT_LEVEL),
        Vram_GetSubBg1TileBase() + BOTTOM_LABELS_TILE * TILE_SIZE, 2, 58, 12);

    /* The points and the name of the spirit. */
    {
        u16 *map;
        int row, tile, column;

        map = G2S_GetBG1ScrPtr() + MAP_AT(13, 1);
        tile = TOP_VALUES_TILE;
        MIi_CpuClearFast(0, Vram_GetSubBg1TileBase() + TOP_VALUES_TILE * TILE_SIZE,
            16 * TOP_ROWS * TILE_SIZE);
        Text_InitArea(&gTextState, TOP_VALUE_COLUMNS, TOP_ROWS);
        for (row = 0; row < TOP_ROWS; row++) {
            for (column = 0; column < TOP_VALUE_COLUMNS; column++) {
                map[column] = tile | MAP_PALETTE(1);
                tile = (u16)(tile + 1);
            }
            map += MAP_COLUMNS;
        }
    }
    {
        SpiritCards spirits = *(const SpiritCards *)gOv017_StatusSpiritCards;
        int spirit;
        int spaceSeen;
        char *s;

        spirit = gOv017_Player.spirit;
        if (spirit == 0) {
            text = GameText_Get(TEXT_SPIRIT_EFFECTS);  /* "None" */
        } else if (gSave.language == LANGUAGE_GERMAN
            || (gSave.language == LANGUAGE_FRENCH
                && spirits.cards[spirit] == CARD_WHITE_MAGICIAN_PIKERU)) {
            /* These names are long: a new line at the second space and at the ones behind it. */
            spaceSeen = 0;
            strcpy(buffer, Card_GetName(spirits.cards[spirit]));
            if (buffer[0] != 0) {
                s = buffer;
                do {
                    if (*s == ' ') {
                        if (spaceSeen) {
                            *s = '\n';
                        } else {
                            spaceSeen = 1;
                        }
                    }
                } while (*++s != 0);
            }
            text = buffer;
        } else {
            text = Card_GetName(spirits.cards[spirit]);
        }
    }
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&gTextState, text, tiles + TOP_VALUES_TILE * TILE_SIZE, 1, 26, 12);
    OS_SPrintf(buffer, GameText_Get(TEXT_DP), gSave.points);
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&gTextState, buffer, tiles + TOP_VALUES_TILE * TILE_SIZE, 2, 2, 12);

    /* The levels. */
    tile = BOTTOM_VALUES_TILE;
    MIi_CpuClearFast(0, Vram_GetSubBg1TileBase() + BOTTOM_VALUES_TILE * TILE_SIZE,
        BOTTOM_VALUE_COLUMNS * BOTTOM_ROWS * TILE_SIZE);
    map = G2S_GetBG1ScrPtr() + MAP_AT(13, 8);
    Text_InitArea(&gTextState, BOTTOM_VALUE_COLUMNS, BOTTOM_ROWS);
    for (y = 0; y < BOTTOM_ROWS; y++) {
        for (x = 0; x < BOTTOM_VALUE_COLUMNS; x++) {
            map[x] = tile | MAP_PALETTE(1);
            tile++;
        }
        map += MAP_COLUMNS;
    }
    OS_SPrintf(buffer, GameText_Get(TEXT_LEVEL), gSave.level);
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&gTextState, buffer, tiles + BOTTOM_VALUES_TILE * TILE_SIZE, 2, 2, 12);
    if (gSave.level >= HIGHEST_LEVEL) {
        value = 0;
    } else {
        value = Player_GetNextLevelExp(gSave.level) - gSave.experience;
    }
    OS_SPrintf(buffer, GameText_Get(TEXT_EXPERIENCE), value);
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&gTextState, buffer, tiles + BOTTOM_VALUES_TILE * TILE_SIZE, 2, 18, 12);
    OS_SPrintf(buffer, GameText_Get(TEXT_LEVEL), gSave.wifiLevel);
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&gTextState, buffer, tiles + BOTTOM_VALUES_TILE * TILE_SIZE, 2, 42, 12);
    if (gSave.wifiLevel >= HIGHEST_LEVEL) {
        value = 0;
    } else {
        value = Player_GetNextLevelExp(gSave.wifiLevel) - gSave.wifiExperience;
    }
    OS_SPrintf(buffer, GameText_Get(TEXT_EXPERIENCE), value);
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&gTextState, buffer, tiles + BOTTOM_VALUES_TILE * TILE_SIZE, 2, 58, 12);

    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(1), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x3ff, 0);
    MIi_CpuCopyFast(colours, DB_BG_PALETTE(2), PALETTE_SIZE);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(2), PALETTE_SIZE);
    REG_DB_BG1CNT &= ~BGCNT_PRIORITY;
    {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG1 | PLANE_BG2);
    }
}
