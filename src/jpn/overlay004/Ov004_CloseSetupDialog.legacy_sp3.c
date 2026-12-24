#include "ov004_wifi.h"

void Ov004_CloseSetupDialog(void) {
    Ov004_RemoveTask(UI_TASKS_FRAME, gOv004_SetupDialog->task);
    gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_WaitBeforeSetupDialogSlidesOut,
                                             0, UI_TASK_PRIORITY);
}
