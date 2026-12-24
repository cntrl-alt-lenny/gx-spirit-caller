#include "ov004_wifi.h"

extern u8 gOv004_AossFound;
extern UiTask *gOv004_AossSearchTask;

void Ov004_RunAossSearch(void) {
    Ov004_ReadAossSearchInput();
    Ov004_UpdateAossSearch();
    Ov004_HandleAossSearchAnswer();
    switch (Ov004_RunAoss()) {
    case 0:
        return;
    case 1:
        if (gOv004_AossSearchTask == 0) {
            return;
        }
        gOv004_AossFound = 1;
        Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_AossSearchTask);
        gOv004_AossSearchTask = 0;
        Ov004_SetScreen(Ov004_FinishAossSearch);
        break;
    case 2:
        if (gOv004_AossSearchTask == 0) {
            return;
        }
        Ov004_StopSound();
        Ov004_OpenSetupDialog(MSG_AOSS_FAILED, 1, 1, -1, 0);
        Ov004_PlaySound(UI_SOUND_REFUSED);
        Ov004_LockButtonBar();
        Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_AossSearchTask);
        gOv004_AossSearchTask = 0;
        Ov004_SetScreen(Ov004_HandleAossDialogAnswer);
        break;
    }
}
