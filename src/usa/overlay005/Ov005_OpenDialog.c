#include "../game/ov005_local.h"

extern char gOv005_DialogBaseFormat[], gOv005_DialogUniteFormat[];

/* Tiles: the frame has nine, and the text its own area. */
#define FRAME_TILE 0x228
#define TEXT_TILE 0x232
#define TEXT_COLUMNS 28
#define TEXT_ROWS 8
#define TEXT_WIDTH (TEXT_COLUMNS * 8)
#define TEXT_TILES (char *)(tiles + 0x4000)

/* flags: DIALOG_OK or DIALOG_YES_NO, and DIALOG_SECOND_LOOK. The window is as high as the text. */
int Ov005_OpenDialog(Dialog *dialog, int flags, char *text) {
    char string[32];
    GraphicsLoadRequest load;
    char basePath[32], unitePath[32];
    int tiles;
    int look, rows, tile, planes;
    u16 *map;

    MIi_CpuClearFast(0, &gOv005_Dialog, sizeof(Dialog));
    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), 0x400);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), 0x400);
    tiles = (int)Vram_GetBankBaseCD() + 0x640;
    MIi_CpuClearFast(0, TEXT_TILES, TEXT_COLUMNS * TEXT_ROWS * TILE_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, TEXT_ROWS);
    Text_DrawWithOutline(&gTextState, text, TEXT_TILES, 2, 2, 12);
    dialog->flags = flags;
    look = 1;
    if (flags & DIALOG_SECOND_LOOK) {
        look++;
    }
    OS_SPrintf(basePath, gOv005_DialogBaseFormat, look);
    OS_SPrintf(unitePath, gOv005_DialogUniteFormat, look);
    GraphicsLoad_Init(&load);
    load.file = File_Load(basePath, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.tileOffset = FRAME_TILE * TILE_SIZE;
    load.useExtendedPalette = 0;
    load.paletteOffset = PALETTE_SIZE;
    load.map = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(unitePath, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0xf80;
    load.useExtendedPalette = 0;
    load.paletteOffset = 6 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    dialog->height = gTextState.y + 12;
    switch (dialog->flags & DIALOG_BUTTONS) {
    case DIALOG_OK: {
        int width;

        dialog->height += 8;
        dialog->buttonY = dialog->height;
        OS_SPrintf(string, GameText_Get(TEXT_OK));
        width = Text_GetWidth(GameText_Get(TEXT_OK), 12);
        width = (TEXT_WIDTH - width) / 2;
        Text_DrawWithOutline(&gTextState, string, TEXT_TILES, width + 2, dialog->height, 12);
        dialog->height += 12;
        break;
    }
    case DIALOG_YES_NO: {
        int width;
        char *answer;

        /* Each answer is in the middle of one half. */
        dialog->height += 8;
        dialog->buttonY = dialog->height;
        answer = GameText_Get(TEXT_YES);
        width = Text_GetWidth(GameText_Get(TEXT_YES), 12);
        width = (TEXT_WIDTH / 2 - width) / 2;
        Text_DrawWithOutline(&gTextState, answer, TEXT_TILES, width, dialog->height, 12);
        answer = GameText_Get(TEXT_NO);
        width = Text_GetWidth(GameText_Get(TEXT_NO), 12);
        width = (TEXT_WIDTH / 2 - width) / 2 + TEXT_WIDTH / 2;
        Text_DrawWithOutline(&gTextState, answer, TEXT_TILES, width, dialog->height, 12);
        dialog->height += 12;
        break;
    }
    }
    {
        int next, y, x;

        map = G2S_GetBG0ScrPtr() + MAP_AT(2, 1);
        next = TEXT_TILE;
        rows = dialog->height / 8;
        if (dialog->height % 8) {
            rows++;
        }
        for (y = 0; y < rows; y++) {
            for (x = 0; x < TEXT_COLUMNS; x++) {
                map[x] = next;
                next = (u16)(next + 1);
            }
            map += MAP_COLUMNS;
        }
    }
    {
        int y, x;
        u16 *frame;

        frame = G2S_GetBG1ScrPtr() + MAP_AT(1, 0);
        for (y = 0; y < rows + 2; y++) {
            for (x = 0; x < TEXT_COLUMNS + 2; x++) {
                switch (x) {
                case 0:
                    if (y == 0) {
                        tile = FRAME_TILE;
                    } else if (y < rows + 1) {
                        tile = FRAME_TILE + 3;
                    } else {
                        tile = FRAME_TILE + 6;
                    }
                    break;
                case TEXT_COLUMNS + 1:
                    if (y == 0) {
                        tile = FRAME_TILE + 2;
                    } else if (y < rows + 1) {
                        tile = FRAME_TILE + 5;
                    } else {
                        tile = FRAME_TILE + 8;
                    }
                    break;
                default:
                    if (y == 0) {
                        tile = FRAME_TILE + 1;
                    } else if (y < rows + 1) {
                        tile = FRAME_TILE + 4;
                    } else {
                        tile = FRAME_TILE + 7;
                    }
                    break;
                }
                frame[x] = tile | MAP_PALETTE(1);
            }
            frame += MAP_COLUMNS;
        }
    }
    dialog->height += 16;
    REG_DB_BG0OFS = SCROLL_Y(dialog->height);
    REG_DB_BG1OFS = SCROLL_Y(dialog->height);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG0 | PLANE_BG1);
    Touch_Init();
    return 1;
}
