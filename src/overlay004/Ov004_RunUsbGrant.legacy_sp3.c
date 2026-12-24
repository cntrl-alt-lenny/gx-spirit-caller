#include "ov004_wifi.h"

void Ov004_RunUsbGrant(void) {
    Ov004_ReadUsbGrantInput();
    Ov004_UpdateUsbGrant();
    Ov004_HandleUsbGrantAnswer();
}
