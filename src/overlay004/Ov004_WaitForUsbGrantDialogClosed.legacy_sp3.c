#include "ov004_wifi.h"

void Ov004_WaitForUsbGrantDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen()) {
        return;
    }
    Ov004_SetScreen(Ov004_CloseUsbGrant);
}
