#include "ov004_wifi.h"

extern UiTask *gOv004_AossSearchTask;

void Ov004_CloseAossSearch(void) {
    UiTask *task;

    Ov004_LockButtonBar();
    task = gOv004_AossSearchTask;
    if (task != 0) {
        Ov004_RemoveTaskNow(UI_TASKS_VBLANK, task);
    }
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutAossSearch);
}
