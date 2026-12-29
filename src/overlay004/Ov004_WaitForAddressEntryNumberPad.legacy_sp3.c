#include "ov004_wifi.h"

void Ov004_WaitForAddressEntryNumberPad(void) {
    if (Ov004_GetNumberPadResult() == 0x1f) {
        return;
    }
    Ov004_SetScreen(Ov004_RunAddressEntry);
}
