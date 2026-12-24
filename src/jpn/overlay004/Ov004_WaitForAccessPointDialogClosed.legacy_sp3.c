#include "ov004_wifi.h"

void Ov004_WaitForAccessPointDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_UnlockScrollBar();
    Ov004_SetScreen(Ov004_RunAccessPoints);
}
