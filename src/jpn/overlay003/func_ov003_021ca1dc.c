#include "../game/ov003_core.h"

extern const StrengthTexts gOv003_StrengthTexts;
extern char gOv003_PathJankenUeBg[];
extern char gOv003_PathNameBar[];
extern char gOv003_PathTuyosaBar[];
extern char gOv003_PathChrfade[];
extern char gOv003_PathJankenSitaBg[];
extern char gOv003_PathNameBarBlue[];
extern char gOv003_PathCoinObj[];
extern char gOv003_PathCoinCursor[];
extern char gOv003_PathCoinKati[];
extern char gOv003_PathSenkouBar[];
extern char gOv003_PathSenkouBarCursor[];
extern char gOv003_PathTimeObj[];
extern char gOv003_PathWfIcons[];
extern char gOv003_PathWlIcons[];

#define TEXT_BUFFER 32

/* The area of the texts on both screens: BG1, tiles. */
#define LABEL_X 15
#define VALUE_X 13
#define VALUE_WIDTH 20
#define NAME_Y 3
#define DECK_Y 8
#define TITLE_Y 13
#define TILES_AT(tiles, tile) ((char *)(tiles) + (tile) * TILE_SIZE)

/* A word above its value. */
#define DRAW_LABEL(screen, tiles, row, id, tile) { \
        u16 *map = (u16 *)(screen) + MAP_AT(LABEL_X, row); \
        char *text; \
        Text_InitArea(&gTextState, 6, 2); \
        text = GameText_Get(id); \
        Text_DrawWithOutline(&gTextState, text, TILES_AT(tiles, tile), x, 3, 10); \
        Ov003_WriteMap(janken, map, tile, 6, 2, 1); \
    }

/* "Strength" for a duelist, who has no title. */
#define DRAW_STRENGTH_LABEL(screen, tiles) { \
        u16 *map = (u16 *)(screen) + MAP_AT(LABEL_X - 1, TITLE_Y); \
        char *text; \
        Text_InitArea(&gTextState, 6, 3); \
        MIi_CpuClearFast(0, TILES_AT(tiles, 0xf8), 18 * TILE_SIZE); \
        if (gSave.language == LANGUAGE_JAPANESE) { \
            x += 8; \
        } \
        text = GameText_Get(TEXT_STRENGTH); \
        Text_DrawWithOutline(&gTextState, text, TILES_AT(tiles, 0xf8), x, 10, 10); \
        Ov003_WriteMap(janken, map, 0xf8, 6, 3, 1); \
    }

/* From x 20 on, or as far to the right as the text allows. */
#define ALIGN(left, width) \
    if (VALUE_WIDTH * 8 - 16 - (width) >= 20) { \
        left += 20; \
    } else { \
        left += VALUE_WIDTH * 8 - 18 - (width); \
    }

/* The name; one that is too long ends with "..". */
#define DRAW_NAME(screen, tiles, side, shortName, letter) { \
        int width; \
        u16 *map; \
        map = (u16 *)(screen) + MAP_AT(VALUE_X, NAME_Y + 2); \
        text = Ov003_GetPlayerName(janken, side); \
        Text_InitArea(&gTextState, VALUE_WIDTH, 2); \
        width = Text_GetWidth(text, 12); \
        if (width > 142) { \
            int length = 0; \
            u32 n; \
            for (n = 0; n < (u32)Runtime_GetStringLength(text); ++n) { \
                letter = ((u8 *)text)[n]; \
                if (letter == ' ') { \
                    length += 6; \
                } else { \
                    length += Text_GetWidth((char *)&letter, 12); \
                } \
                if (length >= 134) { \
                    shortName[n] = '.'; \
                    shortName[n + 1] = '.'; \
                    shortName[n + 2] = 0; \
                    break; \
                } \
                shortName[n] = (char)letter; \
            } \
            width = Text_GetWidth(shortName, 12); \
            ALIGN(x, width) \
            Text_DrawWithOutline(&gTextState, shortName, TILES_AT(tiles, 0x10a), x + 6, 1, 12); \
        } else { \
            ALIGN(x, width) \
            Text_DrawWithOutline(&gTextState, text, TILES_AT(tiles, 0x10a), x + 6, 1, 12); \
        } \
        Ov003_WriteMap(janken, map, 0x10a, VALUE_WIDTH, 2, 0); \
    }

/* The deck or the title. */
#define DRAW_VALUE(tiles, tile) \
    Text_InitArea(&gTextState, VALUE_WIDTH, 2); \
    width = Text_GetWidth(text, 12); \
    ALIGN(x, width) \
    Text_DrawWithOutline(&gTextState, text, TILES_AT(tiles, tile), x + 6, 1, 12); \
    Ov003_WriteMap(janken, map, tile, VALUE_WIDTH, 2, 0);
#define DRAW_DECK(screen, tiles, side) { \
        int x = 0; \
        u16 *map = (u16 *)(screen) + MAP_AT(VALUE_X, DECK_Y + 2); \
        char *text; \
        int width; \
        text = Ov003_GetDeckName(janken, side); \
        DRAW_VALUE(tiles, 0x132) \
    }
#define DRAW_TITLE(screen, tiles, side) { \
        int x = 0; \
        char *text = Ov003_GetPlayerTitle(janken, side); \
        u16 *map = (u16 *)(screen) + MAP_AT(VALUE_X, TITLE_Y + 2); \
        int width; \
        DRAW_VALUE(tiles, 0x15a) \
    }

/* Up to five stars. The strings are Japanese text. */
#define DRAW_STARS(screen, tiles, value) { \
        int stars; \
        char *text; \
        u16 *map; \
        int width; \
        stars = value; \
        if (stars > 5) { \
            stars = 5; \
        } \
        Text_SetWidthModeForLanguage(LANGUAGE_JAPANESE); \
        text = strengthTexts.texts[stars]; \
        map = (u16 *)(screen) + MAP_AT(21, TITLE_Y); \
        Text_InitArea(&gTextState, 10, 3); \
        width = Text_GetWidth(text, 12); \
        Text_DrawWithOutline(&gTextState, text, TILES_AT(tiles, 0x182), (80 - width) / 2, 9, 12); \
        Ov003_WriteMap(janken, map, 0x182, 10, 3, 0); \
        Text_SetWidthModeForLanguage(gSave.language); \
    }

/* The bars behind the texts: two or three equal ones, and a longer one for the strength. */
#define LOAD_BARS(bgLayer, path) \
    GraphicsLoad_Init(&load); \
    load.file = File_Load(path, 4, 0); \
    load.layer = bgLayer; \
    load.tileOffset = 0x200; \
    load.useExtendedPalette = 1; \
    load.paletteOffset = 0; \
    load.extendedSlot = 2; \
    load.x = VALUE_X; \
    load.y = NAME_Y; \
    GraphicsLoad_Run(&load); \
    load.keepTiles = 1; \
    load.extendedSlot = 7; \
    load.y = DECK_Y; \
    GraphicsLoad_Run(&load); \
    if (gSharedState_DuelistIds[index] == 0) { \
        load.keepTiles = 1; \
        load.extendedSlot = 7; \
        load.y = TITLE_Y; \
        GraphicsLoad_Run(&load); \
    } else { \
        Memory_Free(load.file); \
        GraphicsLoad_Init(&load); \
        load.file = File_Load(gOv003_PathTuyosaBar, 4, 0); \
        load.layer = bgLayer; \
        load.tileOffset = 0xe80; \
        load.useExtendedPalette = 1; \
        load.paletteOffset = 0; \
        load.extendedSlot = 7; \
        load.x = VALUE_X; \
        load.y = TITLE_Y; \
        GraphicsLoad_Run(&load); \
    } \
    Memory_Free(load.file);

#define LOAD_BACKGROUND(path, bgLayer) \
    GraphicsLoad_Init(&load); \
    load.file = File_Load(path, 4, 0); \
    load.layer = bgLayer; \
    load.tileOffset = 0x180; \
    load.paletteOffset = 0x60; \
    GraphicsLoad_Run(&load); \
    Memory_Free(load.file);

/* The blinds: the screen is black at first. */
#define LOAD_BLINDS(bgLayer, screen) \
    GraphicsLoad_Init(&load); \
    load.file = File_Load(gOv003_PathChrfade, 4, 0); \
    load.layer = bgLayer; \
    load.tileOffset = 0x40; \
    load.paletteOffset = 0x40; \
    load.map = -1; \
    GraphicsLoad_Run(&load); \
    Memory_Free(load.file); \
    { \
        u16 *map = (u16 *)(screen); \
        int i; \
        for (i = 0; i < 24 * MAP_COLUMNS; i++) { \
            *map++ = MAP_PALETTE(2) | 10; \
        } \
    }

/* Copies two rows of a text in the way that sprites of 32 x 16 pixels need them. */
#define COPY_ORDER_TEXT(memory) \
    MIi_CpuCopyFast((char *)image + source, (char *)(memory) + tile * TILE_SIZE + (int)j / 2, \
        4 * TILE_SIZE); \
    MIi_CpuCopyFast((char *)&image[128] + source, \
        (char *)(memory) + tile * TILE_SIZE + ((i + 1) * 256) / 2, 4 * TILE_SIZE);
#define DRAW_ORDER_TEXT(order, id) { \
        char *text; \
        int i; \
        u32 j, k; \
        MIi_CpuClearFast(0, image, sizeof(image)); \
        Text_InitArea(&gTextState, ORDER_TEXT_COLUMNS, 2); \
        text = GameText_Get(id); \
        Text_DrawWithOutline(&gTextState, text, (char *)image, 2, 2, 12); \
        tile = ORDER_TEXT_TILE(order); \
        for (i = 0, j = 0, k = 0; i < ORDER_TEXT_SPRITES * 2; j += 512, k++, i += 2) { \
            int source = ((int)k * 256) / 2; \
            COPY_ORDER_TEXT(OBJ_TILES) \
            COPY_ORDER_TEXT(SUB_OBJ_TILES) \
        } \
    }

#define LOAD_SPRITES(set, path, picture, colours, engine, paletteSize) \
    Ov003_WriteSpritePaths(&paths, path); \
    SpriteSet_Load(&(set).animationBank, &(set).cellBank, (set).sprites, picture, colours, \
        engine, &paths, 0, paletteSize, (set).files);

/* Everything the two screens need; the upper one first. */
int Ov003_LoadGraphics(Janken *janken) {
    char buffers[4][64];
    int image[ORDER_TEXT_COLUMNS * 2 * TILE_SIZE / 4];
    GraphicsLoadRequest load;
    u16 palette[16];
    StrengthTexts strengthTexts;
    char shortOpponentName[TEXT_BUFFER], shortPlayerName[TEXT_BUFFER];
    SpriteFiles paths;
    int opponentLetter, playerLetter;
    u32 planes;
    int index, x;
    char *text;
    int tile;

    strengthTexts = gOv003_StrengthTexts;
    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x3ff, 0);
    MIi_CpuCopyFast(palette, BG_PALETTE(1), PALETTE_SIZE);
    LOAD_BACKGROUND(gOv003_PathJankenUeBg, LAYER_BG3)
    {
        index = gSharedState.player ^ 1;
        LOAD_BARS(LAYER_BG2, gOv003_PathNameBar)
        x = 2;
        DRAW_LABEL(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), NAME_Y, TEXT_NAME, 0xd4)
        DRAW_LABEL(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), DECK_Y, TEXT_DECK, 0xe0)
        if (gSharedState_DuelistIds[index] == 0) {
            DRAW_LABEL(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), TITLE_Y, TEXT_TITLE, 0xec)
        } else {
            DRAW_STRENGTH_LABEL(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr())
        }
        x = 0;
        DRAW_NAME(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), SIDE_OPPONENT, shortOpponentName,
            opponentLetter)
        DRAW_DECK(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), SIDE_OPPONENT)
        if (gSharedState_DuelistIds[index] == 0) {
            DRAW_TITLE(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), SIDE_OPPONENT)
        } else {
            /* The strength of the deck, not of the duelist. */
            DRAW_STARS(G2_GetBG1ScrPtr(), G2_GetBG1CharPtr(), Deck_LevelToStars(
                Deck_GetLevel(Deck_FindByName(Ov003_GetDeckName(janken, SIDE_OPPONENT)))))
        }
    }
    LOAD_BLINDS(LAYER_BG0, G2_GetBG0ScrPtr())
    REG_BG1OFS = SCROLL_X(-192);
    REG_BG2OFS = SCROLL_X(-192);

    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(0), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x3ff, 0);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(1), PALETTE_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    LOAD_BACKGROUND(gOv003_PathJankenSitaBg, LAYER_DB_BG3)
    {
        index = gSharedState.player;
        LOAD_BARS(LAYER_DB_BG2, gOv003_PathNameBarBlue)
        x = 2;
        DRAW_LABEL(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), NAME_Y, TEXT_NAME, 0xd4)
        DRAW_LABEL(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), DECK_Y, TEXT_DECK, 0xe0)
        if (gSharedState_DuelistIds[index] == 0) {
            DRAW_LABEL(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), TITLE_Y, TEXT_TITLE, 0xec)
        } else {
            DRAW_STRENGTH_LABEL(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase())
        }
        /* x keeps the 2 of the labels here, so the name is 2 pixels further right. */
        DRAW_NAME(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), SIDE_PLAYER, shortPlayerName,
            playerLetter)
        DRAW_DECK(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), SIDE_PLAYER)
        if (gSharedState_DuelistIds[index] == 0) {
            DRAW_TITLE(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), SIDE_PLAYER)
        } else {
            DRAW_STARS(G2S_GetBG1ScrPtr(), Vram_GetSubBg1TileBase(), Duelist_GetStars(gSharedState_DuelistIds[index]))
        }
    }
    LOAD_BLINDS(LAYER_DB_BG0, G2S_GetBG0ScrPtr())
    REG_DB_BG1OFS = SCROLL_X(-192);
    REG_DB_BG2OFS = SCROLL_X(-192);

    paths.ncer = buffers[0];
    paths.nanr = buffers[1];
    paths.ncgr = buffers[2];
    paths.nclr = buffers[3];
    DRAW_ORDER_TEXT(ORDER_FIRST, TEXT_FIRST_TO_GO)
    DRAW_ORDER_TEXT(ORDER_SECOND, TEXT_SECOND_TO_GO)
    MIi_CpuCopyFast(gTextPalette, OBJ_PALETTE(10), PALETTE_SIZE);
    MIi_CpuCopyFast(gTextPalette, DB_OBJ_PALETTE(10), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x3ff, 0);
    MIi_CpuCopyFast(palette, OBJ_PALETTE(11), PALETTE_SIZE);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(11), PALETTE_SIZE);
    {
        int i;

        for (i = 0; i < SIDES; i++) {
            int engine = i > SIDE_PLAYER ? ENGINE_MAIN : ENGINE_SUB;

            Ov003_LoadFigure(janken, i);
            LOAD_SPRITES(janken->coins[i].coin, gOv003_PathCoinObj, COIN_PICTURE, COIN_COLOURS,
                engine, 0x20)
            LOAD_SPRITES(janken->coins[i].cursor, gOv003_PathCoinCursor, CURSOR_PICTURE,
                CURSOR_COLOURS, engine, 0x40)
            LOAD_SPRITES(janken->coins[i].shine, gOv003_PathCoinKati, SHINE_PICTURE,
                SHINE_COLOURS, engine, 0x20)
            LOAD_SPRITES(janken->orders[i].bar, gOv003_PathSenkouBar, ORDER_BAR_PICTURE,
                ORDER_BAR_COLOURS, engine, 0x40)
            LOAD_SPRITES(janken->orders[i].cursor, gOv003_PathSenkouBarCursor,
                ORDER_CURSOR_PICTURE, ORDER_CURSOR_COLOURS, engine, 0x40)
        }
    }
    LOAD_SPRITES(janken->clock, gOv003_PathTimeObj, CLOCK_PICTURE, CLOCK_COLOURS, ENGINE_SUB, 0x40)

    GraphicsLoad_Init(&load);
    load.file = File_Load(
        Link_GetKind() == LINK_WIFI ? gOv003_PathWfIcons : gOv003_PathWlIcons, 4, 0);
    load.layer = LAYER_OBJ;
    load.map = 0;
    load.useExtendedPalette = 1;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    load.layer = LAYER_DB_OBJ;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    /* The figures and the texts start off the screen. Window 0 hides the sprites that would come
     * back on the other side. */
    janken->figureX = -176;
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES_MASK;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES_MASK;
    planes = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_WININ = (REG_WININ & ~WINDOW_0_MASK) | planes;
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_WINOUT = (REG_WINOUT & ~WINDOW_0_MASK) | (planes & ~PLANE_OBJ) | WINDOW_EFFECTS;
    planes = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_WININ = (REG_DB_WININ & ~WINDOW_0_MASK) | planes;
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_WINOUT = (REG_DB_WINOUT & ~WINDOW_0_MASK) | (planes & ~PLANE_OBJ) | WINDOW_EFFECTS;
    REG_WIN0H = 128;
    REG_WIN0V = 192;
    REG_DB_WIN0H = 128;
    REG_DB_WIN0V = 192;
    REG_DISPCNT = (REG_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
    return 1;
}
