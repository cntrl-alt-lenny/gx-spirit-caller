#include "ov004_wifi.h"

void Ov004_WaitForEraseSlotDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunConnectionMenu);
}
