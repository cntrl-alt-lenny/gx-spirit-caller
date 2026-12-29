#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenWarpStep2(void) {
    gOv004_WarpStep2Result = 0;
    Ov004_LoadWarpStep2();
    Ov004_ShowSlotSettingsTitle();
    Ov004_ShowMessage(MSG_25);
    Ov004_ShowWaitIcon(1);
    Ov004_SetScreen(Ov004_FadeInWarpStep2);
}
