#include "../game/ov004_core.h"

void Ov004_ClearConsolePanel(int index) {
    int y = index * ROW_HEIGHT;
    int top = y % 256;
    unsigned short *map;
    int rest;

    if (top > 256 - ROW_HEIGHT) {
        goto wrap;
    }
    map = G2S_GetBG2ScrPtr();
    MIi_CpuClearFast(0, map + (top / 8) * MAP_COLUMNS, sizeof(gOv004_Scene.panelMap));
    return;
wrap:
    map = G2S_GetBG2ScrPtr();
    rest = 256 - top;
    MIi_CpuClearFast(0, map + (top / 8) * MAP_COLUMNS, (rest * MAP_COLUMNS / 8) * 2);
    map = G2S_GetBG2ScrPtr();
    MIi_CpuClearFast(0, map, ((ROW_HEIGHT - rest) * MAP_COLUMNS / 8) * 2);
}
