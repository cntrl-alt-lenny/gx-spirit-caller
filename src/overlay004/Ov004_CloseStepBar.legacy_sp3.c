#include "ov004_wifi.h"

void Ov004_CloseStepBar(void) {
    gOv004_StepBar->closing = TRUE;
    gOv004_StepBar->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_FoldStepsTo3, 0, UI_TASK_PRIORITY);
}
