#include "../game/ov017_core.h"

#define TEXT_TILE 0x2be             /* of BG0 */
#define TEXT_COLUMNS 28
#define TEXT_ROWS 8
#define FRAME_TILE 0x2b4            /* of BG1: three times left, middle, right */

/* Opens the dialog: draws the text and the frame, still above the screen. The height comes from
 * the text. `flags` is DIALOG_NO_BUTTON or DIALOG_OK, and DIALOG_SECOND_LOOK. */
int Ov017_OpenDialog(Dialog *dialog, int flags, char *text) {
    GraphicsLoadRequest load;
    char basePath[32], unitePath[32];
    char *tiles;
    int look, rows, tile, planes;
    u16 *map;

    MIi_CpuClearFast(0, &gOv017_Dialog, sizeof(gOv017_Dialog));
    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), MAP_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE);
    dialog->buttons = flags & 15;
    dialog->visible = 1;

    tiles = Vram_GetSubBg0TileBase() + TEXT_TILE * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, TEXT_COLUMNS * TEXT_ROWS * TILE_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, TEXT_ROWS);
    Text_DrawWithOutline(&gTextState, text, tiles, 2, 2, 12);

    look = 1;
    if (flags & DIALOG_SECOND_LOOK) {
        look++;
    }
    OS_SPrintf(basePath, gOv017_PathDialogBase, look);
    OS_SPrintf(unitePath, gOv017_PathDialogUnite, look);
    GraphicsLoad_Init(&load);
    load.file = File_Load(basePath, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.tileOffset = FRAME_TILE * TILE_SIZE;
    load.useExtendedPalette = 0;
    load.paletteOffset = 6 * PALETTE_SIZE;
    load.map = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(unitePath, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x13200;
    load.useExtendedPalette = 0;
    load.paletteOffset = 5 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(5), PALETTE_SIZE);

    dialog->height = gTextState.y + 12;
    if (dialog->buttons == DIALOG_OK) {
        int width;
        char *label;

        dialog->height += 8;
        dialog->buttonY = dialog->height;
        label = GameText_Get(TEXT_OK);
        width = Text_GetWidth(GameText_Get(TEXT_OK), 12);
        width = (TEXT_COLUMNS * 8 - width) / 2;
        Text_DrawWithOutline(&gTextState, label, tiles, width + 2, dialog->height, 12);
        dialog->height += 12;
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
                map[x] = next | MAP_PALETTE(5);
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
                frame[x] = tile | MAP_PALETTE(6);
            }
            frame += MAP_COLUMNS;
        }
    }
    dialog->height += 24;
    REG_DB_BG0OFS = SCROLL_Y(dialog->height);
    REG_DB_BG1OFS = SCROLL_Y(dialog->height);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG0 | PLANE_BG1);
    Touch_Init();
    return 1;
}
