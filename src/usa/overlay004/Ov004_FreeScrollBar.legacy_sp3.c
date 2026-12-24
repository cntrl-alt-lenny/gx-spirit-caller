#include "ov004_wifi.h"

void Ov004_FreeScrollBar(void) {
    Ov004_RemoveTaskNow(UI_TASKS_FRAME, gOv004_ScrollBar->task);
    Ov004_FreeSprite(gOv004_ScrollBar->thumb);
    Ov004_FreeAndClear(&gOv004_ScrollBar);
}
