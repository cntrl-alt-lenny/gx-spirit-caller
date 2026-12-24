#include "ov004_wifi.h"

void Ov004_UpdateDelay(UiTask *task, void *arg) {
    UiFade *fade = arg;

    fade->frame++;
    if (fade->frame < fade->frames) {
        return;
    }
    fade->running = FALSE;
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}
