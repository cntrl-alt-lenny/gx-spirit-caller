#include "../game/ov004_core.h"

#define FIRST_TILE 65

/* The line at the bottom of the upper screen; 0 clears it. */
void Ov004_ShowStatusText(int text) {
    char *tiles = G2_GetBG1CharPtr();

    Text_InitArea(&gTextState, MAP_COLUMNS, 2);
    MIi_CpuClearFast(0, tiles + FIRST_TILE * TILE_SIZE, 2 * MAP_COLUMNS * TILE_SIZE);
    if (text == 0) {
        return;
    }
    {
        char *string = GameText_Get(text);
        int width = Text_GetWidth(string, 12);

        Text_Draw(&gTextState, string, tiles + FIRST_TILE * TILE_SIZE, 128 - width / 2, 0,
                      12);
    }
    {
        u16 *map = G2_GetBG1ScrPtr();

        Text_WriteMap(&gTextState, map + MAP_AT(0, 22), FIRST_TILE, 0);
    }
}
