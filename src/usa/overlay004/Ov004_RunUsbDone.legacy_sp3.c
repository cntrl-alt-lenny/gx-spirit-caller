#include "ov004_wifi.h"

void Ov004_RunUsbDone(void) {
    Ov004_CountUsbDoneFrames();
    Ov004_UpdateUsbDone();
}
