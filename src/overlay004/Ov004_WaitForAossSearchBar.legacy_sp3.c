#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_WaitForAossSearchBar(void) {
    if (Ov004_GetBarResult() == UI_BAR_SLIDING) {
        return;
    }
    gOv004_AossSearchTask = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_RunAossSearchTask, 0,
                                          UI_TASK_PRIORITY);
    Ov004_SetScreen(Ov004_RunAossSearch);
}
