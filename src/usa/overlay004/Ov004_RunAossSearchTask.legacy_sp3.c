#include "ov004_wifi.h"

void Ov004_RunAossSearchTask(UiTask *task, void *arg) {
    Ov004_ReadInput();
    Ov004_RunTasks(UI_TASKS_FRAME);
    Ov004_ReadAossSearchInput();
    Ov004_HandleAossSearchAnswer();
}
