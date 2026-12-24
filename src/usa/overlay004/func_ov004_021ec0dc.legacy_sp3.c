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
        gOv004_AossFound = 1;
        Ov004_RemoveTaskNow(1, gOv004_AossSearchTask);
        gOv004_AossSearchTask = 0;
        Ov004_SetScreen(Ov004_FinishAossSearch);
        break;
    case 2:
        Ov004_StopSound();
        Ov004_OpenSetupDialog(0xc, 1, 1, -1, 0);
        Ov004_PlaySound(9);
        Ov004_LockButtonBar();
        Ov004_RemoveTaskNow(1, gOv004_AossSearchTask);
        gOv004_AossSearchTask = 0;
        Ov004_SetScreen(Ov004_HandleAossDialogAnswer);
        break;
    }
}
