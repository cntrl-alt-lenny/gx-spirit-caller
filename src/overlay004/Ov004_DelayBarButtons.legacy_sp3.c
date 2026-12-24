#include "ov004_wifi.h"

void Ov004_DelayBarButtons(UiTask *task, void *arg) {
    gOv004_ButtonBar->result = UI_BAR_NONE;
    gOv004_ButtonBar->frames++;
    if (gOv004_ButtonBar->frames < 4) {
        return;
    }
    gOv004_ButtonBar->frames = 0;
    Ov004_SetTaskFunc(task, Ov004_ReadBarButtons);
}
