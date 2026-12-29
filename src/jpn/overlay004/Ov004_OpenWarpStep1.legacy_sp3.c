#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenWarpStep1(void) {
    gOv004_WarpStep1Result = 0;
    Ov004_LoadWarpStep1();
    Ov004_ShowSlotSettingsTitle();
    Ov004_OpenTopMessage(MSG_37, -1, 0);
    Ov004_EnterStep(UI_STEP_3);
    Ov004_ShowMessage(MSG_24);
    Ov004_ShowWaitIcon(0);
    Ov004_PlaySound(UI_SOUND_WAIT);
    Ov004_SetScreen(Ov004_FadeInWarpStep1);
}
