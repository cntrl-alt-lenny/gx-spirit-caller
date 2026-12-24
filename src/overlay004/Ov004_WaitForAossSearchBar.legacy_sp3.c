#include "ov004_wifi.h"

extern UiTask *gOv004_AossSearchTask;

void Ov004_WaitForAossSearchBar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    gOv004_AossSearchTask = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_RunAossSearchTask, 0,
                                          UI_TASK_PRIORITY);
    Ov004_SetScreen(Ov004_RunAossSearch);
}
