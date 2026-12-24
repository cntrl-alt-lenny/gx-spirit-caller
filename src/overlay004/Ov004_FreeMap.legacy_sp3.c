#include "ov004_wifi.h"

void Ov004_FreeMap(void) {
    Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_Map->task);
    Ov004_FreeAndClear(&gOv004_Map);
}
