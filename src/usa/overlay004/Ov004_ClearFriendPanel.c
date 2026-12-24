#include "../game/ov004_core.h"

void Ov004_ClearFriendPanel(int index) {
    int top = (index * ROW_HEIGHT) % 256;
    char *map;

    if (top <= 256 - ROW_HEIGHT) {
        map = G2S_GetBG2ScrPtr();
        MIi_CpuClearFast(0, map + (top / 8) * 64, sizeof(gOv004_Scene.panelMap));
    } else {
        int rest;

        map = G2S_GetBG2ScrPtr();
        rest = 256 - top;
        MIi_CpuClearFast(0, map + (top / 8) * 64, ((rest * MAP_COLUMNS) / 8) * 2);
        map = G2S_GetBG2ScrPtr();
        MIi_CpuClearFast(0, map, (((ROW_HEIGHT - rest) * MAP_COLUMNS) / 8) * 2);
    }
}
