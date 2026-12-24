#include "ov004_wifi.h"

void Ov004_StopStepBar(UiTask *task, void *arg) {
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    gOv004_StepBar->task = 0;
}
