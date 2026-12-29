#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleUsbGrantedDialogAnswer(void) {
    switch (Ov004_GetSetupDialogAnswer()) {
    case 1:
        gOv004_UsbGrantResult = 3;
        Ov004_PlaySound(UI_SOUND_DECIDE);
        break;
    case 0:
        gOv004_UsbGrantResult = 1;
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    default:
        return;
    }
    Ov004_CloseSetupDialog();
    Ov004_SetScreen(Ov004_WaitForUsbGrantedDialogClosed);
}
