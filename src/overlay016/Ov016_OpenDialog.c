#include "game/ov016_core.h"

#define TEXT_TILE 0xf8              /* of BG0 */
#define TEXT_COLUMNS 28
#define TEXT_ROWS 16
#define FRAME_TILE 0xee             /* of BG1: three times left, middle, right */

/* Opens the dialog: draws the text and the frame, still above the screen. The height comes from
 * the text. `flags` is one of DIALOG_NO_BUTTON to DIALOG_YES_NO, and DIALOG_SECOND_LOOK. */
int Ov016_OpenDialog(Dialog *dialog, int flags, char *text) {
    GraphicsLoadRequest load;
    char basePath[32], unitePath[32];
    char *tiles;
    int look, rows, tile, planes;
    u16 *map;

    MIi_CpuClearFast(0, &gOv016_Dialog, sizeof(gOv016_Dialog));
    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), MAP_SIZE / 2);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE / 2);
    dialog->buttons = flags & 15;
    dialog->visible = 1;

    tiles = Vram_GetSubBg0TileBase();
    MIi_CpuClearFast(0, tiles + TEXT_TILE * TILE_SIZE, TEXT_COLUMNS * TEXT_ROWS * TILE_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, TEXT_ROWS);
    Text_DrawWithOutline(&gTextState, text, tiles + TEXT_TILE * TILE_SIZE, 2, 2, 12);

    look = 1;
    if (flags & DIALOG_SECOND_LOOK) {
        look++;
    }
    OS_SPrintf(basePath, gOv016_PathDialogBase, look);
    OS_SPrintf(unitePath, gOv016_PathDialogUnite, look);
    GraphicsLoad_Init(&load);
    load.file = File_Load(basePath, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.tileOffset = FRAME_TILE * TILE_SIZE;
    load.useExtendedPalette = 0;
    load.paletteOffset = 2 * PALETTE_SIZE;
    load.map = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(unitePath, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x13200;
    load.useExtendedPalette = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(0), PALETTE_SIZE);

    dialog->height = gTextState.y + 12;
    switch (dialog->buttons) {
    case DIALOG_OK: {
        int width;
        char *label;

        dialog->height += 8;
        dialog->buttonY = dialog->height;
        label = GameText_Get(TEXT_OK);
        width = Text_GetWidth(GameText_Get(TEXT_OK), 12);
        width = (TEXT_COLUMNS * 8 - width) / 2;
        Text_DrawWithOutline(&gTextState, label, tiles + TEXT_TILE * TILE_SIZE, width + 2,
            dialog->height, 12);
        dialog->height += 12;
        break;
    }
    case DIALOG_YES_NO: {
        int width;
        char *label;

        dialog->height += 8;
        dialog->buttonY = dialog->height;
        label = GameText_Get(TEXT_YES);
        width = Text_GetWidth(GameText_Get(TEXT_YES), 12);
        width = (TEXT_COLUMNS * 8 / 2 - width) / 2;
        Text_DrawWithOutline(&gTextState, label, tiles + TEXT_TILE * TILE_SIZE, width, dialog->height,
            12);
        label = GameText_Get(TEXT_NO);
        width = Text_GetWidth(GameText_Get(TEXT_NO), 12);
        width = (TEXT_COLUMNS * 8 / 2 - width) / 2;
        Text_DrawWithOutline(&gTextState, label, tiles + TEXT_TILE * TILE_SIZE,
            width + TEXT_COLUMNS * 8 / 2, dialog->height, 12);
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
                }
                frame[x] = tile | MAP_PALETTE(2);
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
