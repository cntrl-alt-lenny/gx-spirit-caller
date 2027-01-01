#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleUsbGrantAnswer(void) {
    if (gOv004_UsbGrantResult != 0) {
        return;
    }
    if (Ov004_GetBarResult() != UI_BAR_LEFT) {
        return;
    }
    gOv004_UsbGrantResult = 2;
    Ov004_StopSound();
    Ov004_PlaySound(UI_SOUND_BACK);
    Ov004_SetScreen(Ov004_CloseUsbGrant);
}
