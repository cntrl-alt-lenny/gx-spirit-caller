#include "ov004_wifi.h"

extern u8 gOv004_UsbGrantResult;

void Ov004_HandleUsbGrantAnswer(void) {
    if (gOv004_UsbGrantResult != 0) {
        return;
    }
    if (Ov004_GetBarResult() != 0) {
        return;
    }
    gOv004_UsbGrantResult = 2;
    Ov004_StopSound();
    Ov004_PlaySound(UI_SOUND_BACK);
    Ov004_SetScreen(Ov004_CloseUsbGrant);
}
