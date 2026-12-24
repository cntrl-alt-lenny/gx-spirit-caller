#include "ov004_wifi.h"

void Ov004_FreeOam(void) {
    Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_Oam->task);
    Ov004_FreeAndClear(&gOv004_Oam);
}
