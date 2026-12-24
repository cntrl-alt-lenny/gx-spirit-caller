#include "../game/ov008_core.h"

#define NAME_COLUMNS 64             /* tiles of its text */
#define NAME_ROWS 3
#define NAME_TILE 17

/* Draws the name of the pack in the middle at the top of the upper screen; one that is wider than
 * the screen starts on the left. */
void Ov008_DrawPackName(void) {
    u16 map[NAME_ROWS][MAP_COLUMNS];
    char *tiles;
    int left;
    int i, j;
    u16 tile;

    tiles = (char *)G2_GetBG1CharPtr();
    MIi_CpuClearFast(0, tiles + NAME_TILE * TILE_SIZE, NAME_COLUMNS * NAME_ROWS * TILE_SIZE);
    func_02001cec(&data_02102bb0, NAME_COLUMNS, NAME_ROWS);
    func_0200506c(&data_02102bb0, func_0202c3f8(gOv008_InfoPointer->pack),
        tiles + NAME_TILE * TILE_SIZE, 5, 6, 12);
    left = 0;
    gOv008_InfoPointer->nameWidth = (data_02102bb0.x + 6) & ~7;
    if (gOv008_InfoPointer->nameWidth <= gOv008_InfoPointer->nameAreaWidth) {
        left = ((gOv008_InfoPointer->nameAreaWidth - gOv008_InfoPointer->nameWidth) / 8) / 2;
    }
    for (i = 0; i < NAME_ROWS; i++) {
        for (j = 0; j < MAP_COLUMNS; j++) {
            if (j < left) {
                tile = 0;
            } else {
                tile = NAME_TILE + i * NAME_COLUMNS + (j - left);
            }
            map[i][j] = tile;
        }
    }
    MIi_CpuCopyFast(map, G2_GetBG1ScrPtr(), sizeof(map));
    gOv008_InfoPointer->nameTimer = 0;
}
