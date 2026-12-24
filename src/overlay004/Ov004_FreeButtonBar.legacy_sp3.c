#include "ov004_wifi.h"

void Ov004_FreeButtonBar(UiTask *task, void *arg) {
    int i;

    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    if (gOv004_ButtonBar->task != 0) {
        Ov004_RemoveTask(UI_TASKS_FRAME, gOv004_ButtonBar->task);
    }
    for (i = 0; i < BAR_BUTTONS; i++) {
        if (gOv004_ButtonBar->buttons[i] != 0) {
            Ov004_FreeSprite(gOv004_ButtonBar->buttons[i]);
        }
    }
    Ov004_FreeSprite(gOv004_ButtonBar->frame);
    Ov004_FreeAndClear(&gOv004_ButtonBar);
}
