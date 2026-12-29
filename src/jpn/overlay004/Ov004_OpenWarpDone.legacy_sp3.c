#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenWarpDone(void) {
    gOv004_WarpDoneFrames = 0;
    Ov004_LoadWarpDone();
    Ov004_ShowSlotSettingsTitle();
    Ov004_ShowMessage(MSG_26);
    Ov004_PlaySound(UI_SOUND_SUCCESS);
    Ov004_SetScreen(Ov004_FadeInWarpDone);
}
