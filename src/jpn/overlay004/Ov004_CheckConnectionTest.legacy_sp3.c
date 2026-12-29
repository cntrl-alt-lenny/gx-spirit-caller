#include "../game/ov004_setup_state.h"
#include "../game/dwc_ap.h"
#include "ov004_wifi.h"

void Ov004_CheckConnectionTest(UiTask *task, void *arg) {
    int result = DwcAp_StepConnection();
    if (result == 0) {
        return;
    }
    Ov004_HideSignalIcon();
    Ov004_StopSound();
    if (result > 0) {
        gOv004_TestSucceeded = 1;
        Ov004_PlaySound(UI_SOUND_TEST_SUCCESS);
    } else {
        Ov004_SetTestError(DwcAp_GetConnectionStatus());
        Ov004_PlaySound(UI_SOUND_FAILURE);
    }
    Ov004_SetScreen(Ov004_FadeOutConnectionTest);
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
