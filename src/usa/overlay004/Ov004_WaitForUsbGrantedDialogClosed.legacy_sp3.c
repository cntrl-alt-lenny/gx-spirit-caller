#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_WaitForUsbGrantedDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    if (gOv004_UsbGrantResult == 1) {
        Ov004_SetScreen(Ov004_CloseUsbGrant);
        return;
    }
    Ov004_PlaySound(UI_SOUND_WAIT);
    Ov004_UnlockButtonBar();
    gOv004_UsbGrantResult = 0;
    Ov004_SetUsbSearchCallback(Ov004_HandleUsbGrantEvent);
    Ov004_SetScreen(Ov004_RunUsbGrant);
}
