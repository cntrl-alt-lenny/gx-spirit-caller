#include "ov004_wifi.h"

void Ov004_HideSignalIcon(void) {
    if (gOv004_SignalIcon == 0) {
        return;
    }
    Ov004_RemoveTaskNow(UI_TASKS_FRAME, gOv004_SignalIcon->task);
    Ov004_FreeOamEntry(gOv004_SignalIcon->oam);
    Ov004_FreeAndClear(&gOv004_SignalIcon);
}
