#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenAossSearch(void) {
    gOv004_AossFinishFrames = 0;
    Ov004_LoadAossSearch();
    Ov004_ShowSlotSettingsTitle();
    Ov004_OpenTopMessage(MSG_ABOUT_AOSS, -1, 0);
    Ov004_EnterStep(UI_STEP_3);
    Ov004_ShowMessage(MSG_AOSS_PRESS);
    Ov004_ShowWaitIcon(0);
    Ov004_StartAoss();
    Ov004_PlaySound(UI_SOUND_WAIT);
    Ov004_SetScreen(Ov004_FadeInAossSearch);
}
