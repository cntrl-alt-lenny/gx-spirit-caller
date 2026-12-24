#include "ov004_wifi.h"

void Ov004_WaitForInvalidAddressDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen()) {
        return;
    }
    gOv004_AddressEntry->cursor->attr01 &= 0xc1fffcff;
    Ov004_SetScreen(Ov004_WaitForAddressEntryFade);
}
