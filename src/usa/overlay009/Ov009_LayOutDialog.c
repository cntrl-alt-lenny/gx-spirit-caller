#include "../game/ov009_core.h"

extern int func_0202b0ac(int card);                 /* its name */

/* The text has tiles 0x168 and up in palette 7, the border tiles 0x15e to 0x166 in palette 8. */
#define DIALOG_COLUMNS 28
#define TEXT_WIDTH (DIALOG_COLUMNS * 8)
#define TEXT_TILE 0x168
#define TEXT_TILES(tiles) ((tiles) + TEXT_TILE * 0x20)
enum {
    TILE_TOP_LEFT = 0x15e, TILE_TOP, TILE_TOP_RIGHT,
    TILE_LEFT, TILE_MIDDLE, TILE_RIGHT,
    TILE_BOTTOM_LEFT, TILE_BOTTOM, TILE_BOTTOM_RIGHT
};

/* Writes the text and the words of the buttons, and puts the border around them. */
int Ov009_LayOutDialog(Dialog *dialog, int type, int text) {
    struct {
        char chars[256];
    } string;
    int tiles;
    int rows, tile, planes;
    u16 *map;

    MIi_CpuClearFast(0, &gOv009_Dialog, sizeof(Dialog));
    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), 0x400);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), 0x400);
    dialog->answer = 0;
    dialog->choice = CHOICE_YES;
    dialog->text = text;
    switch (type) {
    case DIALOG_OK:
        dialog->type = DIALOG_OK;
        switch (dialog->text) {
        case TEXT_TOO_EXPENSIVE:
            OS_SPrintf(string.chars, func_0202c06c(dialog->text + TEXT_PASSWORDS),
                gOv009_Keypad.price);
            break;
        case TEXT_NOT_AVAILABLE:
            OS_SPrintf(string.chars, func_0202c06c(dialog->text + TEXT_PASSWORDS));
            break;
        case TEXT_ACQUIRED: {
            const char *format = func_0202c06c(dialog->text + TEXT_PASSWORDS);

            OS_SPrintf(string.chars, format,
                func_0202b0ac(Ov009_GetDisplayCard(&gOv009_Display)));
            break;
        }
        }
        break;
    case DIALOG_YES_NO:
        dialog->type = DIALOG_YES_NO;
        OS_SPrintf(string.chars, func_0202c06c(dialog->text + TEXT_PASSWORDS),
            gOv009_Keypad.price);
        break;
    case DIALOG_NO_BUTTON:
        dialog->type = DIALOG_NO_BUTTON;
        OS_SPrintf(string.chars, func_0202c06c(dialog->text + TEXT_PASSWORDS));
        break;
    }

    tiles = (int)Vram_GetBankBaseCD();
    MIi_CpuClearFast(0, (void *)TEXT_TILES(tiles), 0x1c00);
    func_02001cec(&data_02102bb0, DIALOG_COLUMNS, 8);
    func_0200506c(&data_02102bb0, string.chars, TEXT_TILES(tiles), 2, 2, 12);
    dialog->height = data_02102bb0.y + 12;
    switch (dialog->type) {
    case DIALOG_OK: {
        int width;

        dialog->height += 8;
        dialog->buttonY = dialog->height;
        OS_SPrintf(string.chars, func_0202c06c(TEXT_OK));
        width = func_02005488(func_0202c06c(TEXT_OK), 12);
        width = (TEXT_WIDTH - width) / 2;
        func_0200506c(&data_02102bb0, string.chars, TEXT_TILES(tiles), width + 2, dialog->height,
            12);
        dialog->height += 12;
        break;
    }
    case DIALOG_YES_NO: {
        int width;

        dialog->height += 8;
        dialog->buttonY = dialog->height;
        OS_SPrintf(string.chars, func_0202c06c(TEXT_YES));
        width = func_02005488(func_0202c06c(TEXT_YES), 12);
        width = (TEXT_WIDTH / 2 - width) / 2;
        func_0200506c(&data_02102bb0, string.chars, TEXT_TILES(tiles), width, dialog->height, 12);
        OS_SPrintf(string.chars, func_0202c06c(TEXT_NO));
        width = func_02005488(func_0202c06c(TEXT_NO), 12);
        width = (TEXT_WIDTH / 2 - width) / 2;
        func_0200506c(&data_02102bb0, string.chars, TEXT_TILES(tiles), width + TEXT_WIDTH / 2,
            dialog->height, 12);
        dialog->height += 12;
        break;
    }
    }

    {
        int nextTile, y, x;

        map = (u16 *)((char *)G2S_GetBG0ScrPtr() + 0x44);
        nextTile = TEXT_TILE;
        rows = dialog->height / 8;
        if (dialog->height % 8) {
            rows++;
        }
        for (y = 0; y < rows; y++) {
            for (x = 0; x < DIALOG_COLUMNS; x++) {
                map[x] = nextTile | 0x7000;
                nextTile = (u16)(nextTile + 1);
            }
            map += 32;
        }
    }
    {
        int y, x;
        u16 *border = (u16 *)((char *)G2S_GetBG1ScrPtr() + 2);

        for (y = 0; y < rows + 2; y++) {
            for (x = 0; x < DIALOG_COLUMNS + 2; x++) {
                switch (x) {
                case 0:
                    if (y == 0) {
                        tile = TILE_TOP_LEFT;
                    } else if (y < rows + 1) {
                        tile = TILE_LEFT;
                    } else {
                        tile = TILE_BOTTOM_LEFT;
                    }
                    break;
                case DIALOG_COLUMNS + 1:
                    if (y == 0) {
                        tile = TILE_TOP_RIGHT;
                    } else if (y < rows + 1) {
                        tile = TILE_RIGHT;
                    } else {
                        tile = TILE_BOTTOM_RIGHT;
                    }
                    break;
                default:
                    if (y == 0) {
                        tile = TILE_TOP;
                    } else if (y < rows + 1) {
                        tile = TILE_MIDDLE;
                    } else {
                        tile = TILE_BOTTOM;
                    }
                }
                border[x] = tile | 0x8000;
            }
            border += 32;
        }
    }

    dialog->height += 16;
    REG_DB_BG0OFS = SCROLL_Y(dialog->height);
    REG_DB_BG1OFS = SCROLL_Y(dialog->height);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | (PLANE_BG0 | PLANE_BG1));
    return 1;
}
