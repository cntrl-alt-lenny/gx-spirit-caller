#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenUsbInsert(void) {
    gOv004_UsbInsertAnswer = 0;
    Ov004_LoadUsbInsert();
    Ov004_ShowTitle(UI_TITLE_USB);
    Ov004_OpenTopMessage(MSG_ABOUT_USB, -1, 0);
    Ov004_EnterStep(UI_STEP_2);
    Ov004_ShowMessage(MSG_USB_INSERT);
    Ov004_SetScreen(Ov004_FadeInUsbInsert);
}
