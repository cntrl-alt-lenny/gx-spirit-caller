#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleMoveSendingEvent(int mode) {
    if (mode == 2) {
        Ov004_EraseAllSettings();
        gOv004_MoveSendingResult = 1;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_SUCCESS);
    } else if (mode == 3) {
        gOv004_MoveSendingResult = 2;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_FAILURE);
    } else {
        gOv004_MoveSendingResult = 0;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_FAILURE);
    }
    Ov004_SetMoveCallback(0);
    Ov004_EndSettingsMove();
    Ov004_SetScreen(Ov004_FadeOutMoveSending);
}
