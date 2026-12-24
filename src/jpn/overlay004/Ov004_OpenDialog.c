#include "../game/ov004_core.h"

extern char gOv004_PathDialogBase[];
extern char gOv004_PathDialogUnite[];
#define TEXT_COLUMNS 28
#define FRAME_COLUMNS (TEXT_COLUMNS + 2)
#define TEXT_WIDTH (TEXT_COLUMNS * 8)
#define FRAME_TILE(n) ((n) + 0x201)     /* nine: the corners, the edges and the middle */
#define TEXT_TILE 0x20b
#define MAP_BYTES(x, y) (MAP_AT(x, y) * 2)

/* The window is as high as its text. */
int Ov004_OpenDialog(Dialog *dialog, const char *text, int flags) {
    char framePath[32];
    char buttonPath[32];
    BackgroundLoad load;
    int tiles;
    int buttons;
    int rows;
    int y, x, frameY, frameX;
    u16 *map;
    u16 tile;

    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), 2 * MAP_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), 2 * MAP_SIZE);
    MIi_CpuClearFast(0, (void *)Vram_GetBankBaseCD(), TILE_SIZE);
    tiles = Vram_GetBankBaseCD() + TEXT_TILE * TILE_SIZE;
    MIi_CpuClearFast(0, (void *)tiles, TEXT_COLUMNS * 18 * TILE_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, 18);
    Text_DrawWithOutline(&gTextState, (char *)text, (char *)tiles, 2, 2, 12);
    dialog->choice = CHOICE_YES;
    dialog->timer = 0;
    if ((dialog->flags & DIALOG_SECOND_LOOK) != (flags & DIALOG_SECOND_LOOK)) {
        int look = 1;

        if (flags & DIALOG_SECOND_LOOK) {
            look++;
        }
        OS_SPrintf(framePath, gOv004_PathDialogBase, look);
        OS_SPrintf(buttonPath, gOv004_PathDialogUnite, look);
        GraphicsLoad_Init(&load);
        load.file = File_Load(framePath, 4, 0);
        load.layer = LAYER_DB_BG1;
        load.tileOffset = DIALOG_FRAME_TILES;
        load.paletteOffset = 2 * PALETTE_SIZE;
        load.map = -1;
        load.useExtendedPalette = 0;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
        GraphicsLoad_Init(&load);
        load.file = File_Load(buttonPath, 4, 0);
        load.layer = LAYER_DB_OBJ;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.useExtendedPalette = 0;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
    }
    dialog->flags = flags;
    buttons = flags & DIALOG_BUTTONS;
    dialog->height = gTextState.y + 20;
    dialog->buttonY = dialog->height;
    if (buttons == DIALOG_OK) {
        char *label = GameText_Get(TEXT_OK);

        Text_DrawWithOutline(&gTextState, label, (char *)tiles,
                      TEXT_WIDTH / 2 - Text_GetWidth(GameText_Get(TEXT_OK), 12) / 2,
                      dialog->height, 12);
        dialog->height += 12;
    } else if (buttons == DIALOG_CANCEL) {
        char *label = GameText_Get(TEXT_CANCEL);

        Text_DrawWithOutline(&gTextState, label, (char *)tiles,
                      TEXT_WIDTH / 2 - Text_GetWidth(GameText_Get(TEXT_CANCEL), 12) / 2,
                      dialog->height, 12);
        dialog->height += 12;
    } else if (buttons == DIALOG_YES_NO) {
        char *label = GameText_Get(TEXT_YES);

        Text_DrawWithOutline(&gTextState, label, (char *)tiles,
                      (TEXT_WIDTH / 2 - Text_GetWidth(GameText_Get(TEXT_YES), 12)) / 2,
                      dialog->height, 12);
        label = GameText_Get(TEXT_NO);
        Text_DrawWithOutline(&gTextState, label, (char *)tiles,
                      TEXT_WIDTH / 2 +
                      (TEXT_WIDTH / 2 - Text_GetWidth(GameText_Get(TEXT_NO), 12)) / 2,
                      dialog->height, 12);
        dialog->height += 12;
    } else {
        dialog->height -= 8;
    }

    map = (u16 *)((char *)G2S_GetBG0ScrPtr() + MAP_BYTES(2, 1));
    tile = TEXT_TILE;
    rows = dialog->height / 8;
    if (dialog->height % 8) {
        rows++;
    }
    for (y = 0; y < rows; y++) {
        for (x = 0; x < TEXT_COLUMNS; x++) {
            map[x] = tile | MAP_PALETTE(3);
            tile++;
        }
        map += MAP_COLUMNS;
    }
    map = (u16 *)((char *)G2S_GetBG1ScrPtr() + MAP_BYTES(1, 0));
    for (frameY = 0; frameY < rows + 2; frameY++) {
        for (frameX = 0; frameX < FRAME_COLUMNS; frameX++) {
            u16 frameTile;

            switch (frameX) {
            case 0:
                if (frameY == 0) {
                    frameTile = FRAME_TILE(0);
                } else if (frameY < rows + 1) {
                    frameTile = FRAME_TILE(3);
                } else {
                    frameTile = FRAME_TILE(6);
                }
                break;
            case FRAME_COLUMNS - 1:
                if (frameY == 0) {
                    frameTile = FRAME_TILE(2);
                } else if (frameY < rows + 1) {
                    frameTile = FRAME_TILE(5);
                } else {
                    frameTile = FRAME_TILE(8);
                }
                break;
            default:
                if (frameY == 0) {
                    frameTile = FRAME_TILE(1);
                } else if (frameY < rows + 1) {
                    frameTile = FRAME_TILE(4);
                } else {
                    frameTile = FRAME_TILE(7);
                }
                break;
            }
            map[frameX] = frameTile | MAP_PALETTE(2);
        }
        map += MAP_COLUMNS;
    }
    dialog->height += 24;
    if ((dialog->flags & DIALOG_BUTTONS) == DIALOG_AT_ONCE) {
        int bottom = dialog->height + (SCREEN_HEIGHT - dialog->height) / 2 - 8;

        REG_DB_BG0OFS = SCROLL_Y(dialog->height - bottom);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height - bottom);
        dialog->state = DIALOG_OPEN;
    } else {
        REG_DB_BG0OFS = SCROLL_Y(dialog->height);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height);
        dialog->state = DIALOG_COMING;
    }
    SetPlanes(&REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1, 1);
    return 1;
}
