#include "../game/ov006_tables.h"

extern const char gOv006_PathTypeIcon[];        /* /duel2d/type16_%s */

/* For one of the rows; type 0 clears it. */
int Ov006_LoadTypeIcon(ListPage *page, int type, int row) {
    BackgroundLoad load;
    char path[32];

    if (type != 0) {
        char *file;

        OS_SPrintf(path, gOv006_PathTypeIcon, gOv006_TypeIconNames[type]);
        file = File_Load(path, 4, 0);
        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = LAYER_DB_BG3;
        load.map = -1;
        load.tileOffset = ((row << 2) + TILE_TYPES) * TILE_SIZE;
        load.paletteOffset = (row + PALETTE_TYPES) * PALETTE_SIZE;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    } else {
        MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + (((row << 2) + TILE_TYPES) * TILE_SIZE),
            4 * TILE_SIZE);
    }
    return 1;
}
