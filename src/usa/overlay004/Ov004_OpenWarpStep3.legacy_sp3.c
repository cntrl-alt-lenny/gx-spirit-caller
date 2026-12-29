#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenWarpStep3(void) {
    gOv004_WarpStep3Result = 0;
    Ov004_LoadWarpStep3();
    Ov004_ShowSlotSettingsTitle();
    Ov004_ShowMessage(MSG_2A);
    Ov004_ShowWaitIcon(2);
    Ov004_SetScreen(Ov004_FadeInWarpStep3);
}
