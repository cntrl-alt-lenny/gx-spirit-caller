#include "ov004_wifi.h"

void Ov004_SendTopPicture(UiTask *task, void *arg) {
    DC_FlushRange(gOv004_TopPicture, SCREEN_MAP_SIZE);
    GXS_LoadBG1Scr(gOv004_TopPicture, 0, SCREEN_MAP_SIZE);
    Ov004_FreeFile(gOv004_TopPicture);
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}
