#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleAossSearchAnswer(void) {
    if (Ov004_GetBarResult() != UI_BAR_LEFT) {
        return;
    }
    if (gOv004_AossSearchTask == 0) {
        return;
    }
    Ov004_RemoveTask(UI_TASKS_VBLANK, gOv004_AossSearchTask);
    gOv004_AossSearchTask = 0;
    Ov004_LockButtonBar();
    Ov004_SetScreen(Ov004_CancelAossSearch);
}
