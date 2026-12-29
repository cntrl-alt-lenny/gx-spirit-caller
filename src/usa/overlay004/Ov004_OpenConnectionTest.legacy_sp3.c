#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenConnectionTest(void) {
    int mode;

    gOv004_TestSucceeded = 0;
    Ov004_LoadConnectionTest();
    Ov004_GetScreenArgs(0, &mode);
    if (mode == 0) {
        Ov004_OpenTopMessage(MSG_ABOUT_TEST, -1, 0);
    }
    Ov004_EnterStep(UI_STEP_3);
    if (mode == 0) {
        Ov004_ShowSlotSettingsTitle();
    }
    Ov004_ShowMessage(MSG_TESTING);
    Ov004_ShowWaitIcon(0);
    Ov004_StartConnectionTest();
    Ov004_ShowSignalIcon(0);
    Ov004_PlaySound(UI_SOUND_TEST);
    Ov004_SetScreen(Ov004_FadeInConnectionTest);
}
