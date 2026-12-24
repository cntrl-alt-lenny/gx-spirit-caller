#include "ov004_wifi.h"

void Ov004_WaitForWarpStep3DialogClosed(void) {
    if (Ov004_IsSetupDialogOpen()) {
        return;
    }
    Ov004_SetScreen(Ov004_CloseWarpStep3);
}
