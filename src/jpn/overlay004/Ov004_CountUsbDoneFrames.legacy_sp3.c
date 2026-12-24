#include "ov004_wifi.h"

extern u8 gOv004_UsbDoneFrames;

void Ov004_CountUsbDoneFrames(void) {
    gOv004_UsbDoneFrames++;
    if (gOv004_UsbDoneFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutUsbDone);
}
