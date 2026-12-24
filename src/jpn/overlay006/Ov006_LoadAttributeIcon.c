#include "../game/ov006_tables.h"

extern const char gOv006_PathAttributeIcon[];   /* /duel2d/attr16_%s */

/* For one of the rows; attribute 0 clears it. */
int Ov006_LoadAttributeIcon(ListPage *page, int attribute, int row) {
    BackgroundLoad load;
    char path[32];

    if (attribute != 0) {
        char *file;

        OS_SPrintf(path, gOv006_PathAttributeIcon, gOv006_AttributeIconNames[attribute]);
        file = File_Load(path, 4, 0);
        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = LAYER_DB_BG3;
        load.map = -1;
        load.tileOffset = ((row << 2) + TILE_ATTRIBUTES) * TILE_SIZE;
        load.paletteOffset = (row + PALETTE_ATTRIBUTES) * PALETTE_SIZE;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    } else {
        MIi_CpuClearFast(0,
            (char *)G2S_GetBG3CharPtr() + (((row << 2) + TILE_ATTRIBUTES) * TILE_SIZE),
            4 * TILE_SIZE);
    }
    return 1;
}
