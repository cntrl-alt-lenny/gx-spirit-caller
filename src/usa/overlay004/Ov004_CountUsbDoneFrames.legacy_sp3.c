#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CountUsbDoneFrames(void) {
    gOv004_UsbDoneFrames++;
    if (gOv004_UsbDoneFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutUsbDone);
}
