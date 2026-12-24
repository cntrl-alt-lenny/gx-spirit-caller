#include "ov004_wifi.h"

/* Task: asks the link to close until it does. */
void Ov004_CloseMove(UiTask *task, void *arg) {
    if (!Ov004_StopMove()) {
        return;
    }
    gOv004_SettingsMove->closing = TRUE;
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
