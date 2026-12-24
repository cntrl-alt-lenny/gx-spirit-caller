#include "ov004_wifi.h"

void Ov004_UpdateTimedSetupDialog(UiTask *task, void *arg) {
    gOv004_SetupDialog->selected = -1;
    gOv004_SetupDialog->timer++;
    if (gOv004_SetupDialog->timer < 0x78) {
        return;
    }
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_WaitBeforeSetupDialogSlidesOut,
                                             0, UI_TASK_PRIORITY);
}
