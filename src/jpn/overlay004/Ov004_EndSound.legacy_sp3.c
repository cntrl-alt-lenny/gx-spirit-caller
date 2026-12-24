#include "ov004_wifi.h"

void Ov004_EndSound(void) {
    Ov004_RemoveTask(UI_TASKS_FRAME, gOv004_Sound->task);
    Ov004_FreeAndClear(&gOv004_Sound);
}
