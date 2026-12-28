#include "game/ov016_core.h"

/* The texts of the upper screen, in tiles. */
#define SCREEN_TITLE_TILE 2         /* of BG0 */
#define OWN_CODE_TILE 0x37a         /* of BG1: the titles above the two codes */
#define OWN_CODE_COLUMNS 20
#define NEW_CODE_TILE 0x3b6
#define NEW_CODE_COLUMNS 27

/* Builds the page for a friend code: the upper screen, the key pictures' background and cursor,
 * and the player's own code in digits. Ov016_UpdateCodeInput loads the rest. */
int Ov016_OpenCodeInput(CodeInput *input) {
    GraphicsLoadRequest load;
    u16 colours[16];
    SpriteFiles files;
    u16 *map;
    char *tiles;
    int x;
    char *text;
    u16 tile;
    int i, j;
    int row, column;
    u16 *newCodeMap;
    u64 rest;

    MIi_CpuClearFast(0, &gOv016_CodeInput, sizeof(gOv016_CodeInput));
    input->row = 3;                 /* the key 0 */

    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_256_COLOURS | BG_TILES(1)
        | BG_MAP(3);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathBgMycode, 4, 0);
    load.layer = LAYER_BG2;
    load.left = 0;
    load.right = 32;
    load.useExtendedPalette = 1;
    load.extendedSlot = 2;
    load.bottom = 9;
    load.y = 4;
    load.top = 0;
    load.tileOffset = 0x1ec0;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.useArea = 1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathBgNewcode, 4, 0);
    load.layer = LAYER_BG2;
    load.tileOffset = 0x4580;
    load.useExtendedPalette = 1;
    load.extendedSlot = 2;
    load.left = 0;
    load.right = 32;
    load.paletteOffset = 2 * EXTENDED_PALETTE_SIZE;
    load.top = 0;
    load.bottom = 8;
    load.useArea = 1;
    load.y = 13;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

    MIi_CpuClearFast(0, G2_GetBG0CharPtr() + SCREEN_TITLE_TILE * TILE_SIZE,
        SCREEN_TITLE_COLUMNS * 2 * TILE_SIZE);
    Text_InitArea(&gTextState, SCREEN_TITLE_COLUMNS, 2);
    text = GameText_Get(TEXT_CODE_INPUT);
    tiles = G2_GetBG0CharPtr();
    x = (SCREEN_TITLE_COLUMNS * 8 - Text_GetWidth(GameText_Get(TEXT_CODE_INPUT), 12)) / 2 + 1;
    Text_DrawWithOutline(&gTextState, text, tiles + SCREEN_TITLE_TILE * TILE_SIZE, x, 2, 12);

    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + OWN_CODE_TILE * TILE_SIZE,
        OWN_CODE_COLUMNS * 3 * TILE_SIZE);
    Text_InitArea(&gTextState, OWN_CODE_COLUMNS, 3);
    text = GameText_Get(TEXT_OWN_CODE);
    tiles = G2_GetBG1CharPtr();
    Text_Draw(&gTextState, text, tiles + OWN_CODE_TILE * TILE_SIZE, 2, 6, 12);
    map = G2_GetBG1ScrPtr() + MAP_AT(4, 5);
    tile = OWN_CODE_TILE;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < OWN_CODE_COLUMNS; j++) {
            map[j] = tile | MAP_PALETTE(4);
            tile++;
        }
        map += MAP_COLUMNS;
    }

    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + NEW_CODE_TILE * TILE_SIZE,
        NEW_CODE_COLUMNS * 2 * TILE_SIZE);
    Text_InitArea(&gTextState, NEW_CODE_COLUMNS, 2);
    if (gSave.language < LANGUAGE_ITALIAN) {
        text = GameText_Get(TEXT_CODE_SO_FAR);
        tiles = G2_GetBG1CharPtr();
        Text_Draw(&gTextState, text, tiles + NEW_CODE_TILE * TILE_SIZE, 2, 4, 12);
    } else {
        text = GameText_Get(TEXT_CODE_SO_FAR);
        tiles = G2_GetBG1CharPtr();
        Text_Draw(&gTextState, text, tiles + NEW_CODE_TILE * TILE_SIZE, 2, 5, 10);
    }
    newCodeMap = G2_GetBG1ScrPtr() + MAP_AT(4, 14);
    tile = NEW_CODE_TILE;
    for (row = 0; row < 2; row++) {
        for (column = 0; column < NEW_CODE_COLUMNS; column++) {
            newCodeMap[column] = tile | MAP_PALETTE(5);
            tile++;
        }
        newCodeMap += MAP_COLUMNS;
    }
    Palette_MakeGradient(colours, 0x7fff, 0x50e3);
    MIi_CpuCopyFast(colours, BG_PALETTE(4), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x7fff, 0x1438);
    MIi_CpuCopyFast(colours, BG_PALETTE(5), PALETTE_SIZE);

    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(5);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathBgButtonframe, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x5700;
    load.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

    files = gOv016_FcUeFiles;
    Sprite_DoNothing();
    SpriteSet_Load(&input->animationBank, &input->cellBank, input->sprites, 0, 0, ENGINE_MAIN,
        &files, 1, EXTENDED_PALETTE_SIZE, input->files);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathCursor, 4, 0);
    load.layer = LAYER_OBJ;
    load.tileOffset = 0x4000;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathCursorSita, 4, 0);
    load.tileOffset = 0x15400;
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.paletteOffset = 4 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

    rest = DWC_CreateFriendKey(&gSave_DwcUserData);
    if (rest) {
        int low, high;

        for (low = 0; low < 8; low++) {
            input->ownLow |= (u32)(rest % 10) << (low * 4);
            rest = rest / 10;
        }
        for (high = 0; high < CODE_DIGITS - 8; high++) {
            input->ownHigh |= (u32)(rest % 10) << (high * 4);
            rest = rest / 10;
        }
        input->ownHigh |= 0xffff0000;
    } else {
        input->ownLow = -1;
        input->ownHigh = -1;
    }
    input->low = -1;
    input->high = -1;
    {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG1);
    }
    return 1;
}
