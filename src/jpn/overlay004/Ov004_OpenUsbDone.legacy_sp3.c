#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenUsbDone(void) {
    gOv004_UsbDoneFrames = 0;
    Ov004_LoadUsbDone();
    Ov004_ShowTitle(UI_TITLE_USB);
    Ov004_ShowMessage(MSG_USB_DONE);
    Ov004_PlaySound(UI_SOUND_SUCCESS);
    Ov004_SetScreen(Ov004_FadeInUsbDone);
}
