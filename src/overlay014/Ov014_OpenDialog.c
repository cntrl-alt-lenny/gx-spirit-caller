#include "game/ov014_core.h"

#define TEXT_TILE 0x14a             /* of BG0 */
#define TEXT_COLUMNS 28
#define TEXT_ROWS 8
#define TEXT_WIDTH (TEXT_COLUMNS * 8)
#define FRAME_TILE 0x140            /* of BG1: three times left, middle, right */

/* Opens the dialog: draws "Is this OK?", "YES", "NO" and the frame, still above the screen. */
int Ov014_OpenDialog(YesNoDialog *dialog) {
    char *tiles;
    int rows, tile, planes;
    u16 *map;

    MIi_CpuClearFast(0, &gOv014_Dialog, sizeof(gOv014_Dialog));
    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), MAP_SIZE / 2);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE / 2);
    tiles = Vram_GetSubBg0TileBase();
    MIi_CpuClearFast(0, tiles + TEXT_TILE * TILE_SIZE, TEXT_COLUMNS * TEXT_ROWS * TILE_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, TEXT_ROWS);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_IS_THIS_OK), tiles + TEXT_TILE * TILE_SIZE,
        2, 2, 12);
    dialog->height = gTextState.y + 20;
    dialog->buttonY = dialog->height;
    /* Each answer is in the middle of one half. */
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_YES), tiles + TEXT_TILE * TILE_SIZE,
        (TEXT_WIDTH / 2 - Text_GetWidth(GameText_Get(TEXT_YES), 12)) / 2, dialog->height, 12);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_NO), tiles + TEXT_TILE * TILE_SIZE,
        (TEXT_WIDTH / 2 - Text_GetWidth(GameText_Get(TEXT_NO), 12)) / 2 + TEXT_WIDTH / 2,
        dialog->height, 12);
    dialog->height += 12;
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
                map[x] = next | MAP_PALETTE(3);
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
    return 1;
}
