#include "ov004_wifi.h"

void Ov004_SetUsbSearchCallback(UsbApCallback callback) {
    gOv004_UsbSearch->callback = callback;
}
