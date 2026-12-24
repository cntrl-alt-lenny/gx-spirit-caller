#include "../game/ov004_core.h"

#define PANEL_ROWS (ROW_HEIGHT / 8)

/* The frame of a row. The map is 256 pixels high, so a row can start at its end and go on at the
 * top. */
void Ov004_DrawConsolePanel(int index, int palette) {
    ConnectScene *scene = &gOv004_Scene;
    int x, y, first;
    int top, rest, entries;
    char *map;

    for (y = 0, first = 0; y < PANEL_ROWS; y++) {
        for (x = 0; x < MAP_COLUMNS; x++) {
            scene->panelMap[0][first + x] =
                (scene->panelMap[0][first + x] & 0xfff) | MAP_PALETTE(palette);
        }
        first += MAP_COLUMNS;
    }
    top = (index * ROW_HEIGHT) % 256;
    if (top <= 256 - ROW_HEIGHT) {
        map = (char *)G2S_GetBG2ScrPtr() + (top / 8) * 64;
        MIi_CpuCopyFast(scene->panelMap, map, sizeof(scene->panelMap));
        return;
    }
    map = (char *)G2S_GetBG2ScrPtr() + (top / 8) * 64;
    rest = 256 - top;
    entries = (rest * MAP_COLUMNS) / 8;
    MIi_CpuCopyFast(scene->panelMap, map, entries * 2);
    MIi_CpuCopyFast(scene->panelMap[0] + entries, G2S_GetBG2ScrPtr(),
                    ((ROW_HEIGHT - rest) * MAP_COLUMNS / 8) * 2);
}
