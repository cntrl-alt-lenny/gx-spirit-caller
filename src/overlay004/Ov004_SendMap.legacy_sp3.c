#include "ov004_wifi.h"

/* Task: sends the map of BG2 if it was changed. */
void Ov004_SendMap(UiTask *task, void *arg) {
    if (gOv004_Map->dirty == 0) {
        return;
    }
    DC_FlushRange(gOv004_Map->map, SCREEN_MAP_SIZE);
    GX_LoadBG2Scr(gOv004_Map->map, 0, SCREEN_MAP_SIZE);
    gOv004_Map->dirty = FALSE;
}
