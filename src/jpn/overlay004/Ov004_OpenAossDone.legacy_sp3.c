#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenAossDone(void) {
    gOv004_AossDoneFrames = 0;
    Ov004_LoadAossDone();
    Ov004_ShowSlotSettingsTitle();
    Ov004_ShowMessage(MSG_AOSS_DONE);
    Ov004_PlaySound(UI_SOUND_SUCCESS);
    Ov004_SetScreen(Ov004_FadeInAossDone);
}
