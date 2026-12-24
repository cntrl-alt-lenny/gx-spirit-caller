#include "ov004_wifi.h"

void Ov004_SendTitle(UiTask *task, void *arg) {
    DC_FlushRange(gOv004_Title, TITLE_SIZE);
    GX_LoadBG1Scr(gOv004_Title, 0, TITLE_SIZE);
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}
