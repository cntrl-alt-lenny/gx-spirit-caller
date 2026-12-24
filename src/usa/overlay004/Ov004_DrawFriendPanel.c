#include "../game/ov004_core.h"

#define PANEL_ROWS (ROW_HEIGHT / 8)

/* The map is 256 pixels high, so a row can start at its end and go on at the top. */
static inline void CopyPanel(ConnectScene *scene, int index) {
    int rest, top;
    u16 *map;

    top = (index * ROW_HEIGHT) % 256;
    if (top <= 256 - ROW_HEIGHT) {
        map = G2S_GetBG2ScrPtr();
        map += (top / 8) * MAP_COLUMNS;
        MIi_CpuCopyFast(scene->panelMap, map, sizeof(scene->panelMap));
    } else {
        map = G2S_GetBG2ScrPtr();
        rest = 256 - top;
        map += (top / 8) * MAP_COLUMNS;
        MIi_CpuCopyFast(scene->panelMap, map, ((rest * MAP_COLUMNS) / 8) * 2);
        map = G2S_GetBG2ScrPtr();
        MIi_CpuCopyFast(scene->panelMap[0] + (rest * MAP_COLUMNS) / 8, map,
                        (((ROW_HEIGHT - rest) * MAP_COLUMNS) / 8) * 2);
    }
}

/* The frame of a row. */
void Ov004_DrawFriendPanel(int index, int palette) {
    ConnectScene *scene = &gOv004_Scene;
    int x, y, first;

    for (y = 0, first = 0; y < PANEL_ROWS; y++, first += MAP_COLUMNS) {
        for (x = 0; x < MAP_COLUMNS; x++) {
            scene->panelMap[0][first + x] =
                (scene->panelMap[0][first + x] & 0xfff) | MAP_PALETTE(palette);
        }
    }
    CopyPanel(scene, index);
}
