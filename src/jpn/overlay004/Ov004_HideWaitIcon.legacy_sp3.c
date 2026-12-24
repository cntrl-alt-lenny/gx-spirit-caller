#include "ov004_wifi.h"

void Ov004_HideWaitIcon(void) {
    Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_WaitIcon->task);
    Ov004_FreeOamEntry(gOv004_WaitIcon->oam);
    Ov004_FreeAndClear(&gOv004_WaitIcon);
}
