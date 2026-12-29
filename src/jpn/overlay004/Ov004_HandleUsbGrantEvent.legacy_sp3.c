#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleUsbGrantEvent(int mode) {
    if (gOv004_UsbGrantResult != 0) {
        return;
    }
    switch (mode) {
    case 0:
        gOv004_UsbGrantResult = 3;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_FAILURE);
        Ov004_OpenSetupDialog(MSG_USB_NOT_IN_RANGE, 1, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleUsbGrantDialogAnswer);
        break;
    case 1:
        gOv004_UsbGrantResult = 1;
        Ov004_StopSound();
        Ov004_SetScreen(Ov004_CloseUsbGrant);
        break;
    case 2:
        Ov004_StopSound();
        Ov004_SetUsbSearchCallback(0);
        Ov004_OpenSetupDialog(MSG_USB_ALREADY_GRANTED, 0, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleUsbGrantedDialogAnswer);
        break;
    case 3:
        gOv004_UsbGrantResult = 2;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_REFUSED);
        Ov004_SetScreen(Ov004_CloseUsbGrant);
        break;
    }
}
