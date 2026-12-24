#include "ov004_wifi.h"

void Ov004_WaitForWarpStep2DialogClosed(void) {
    if (Ov004_IsSetupDialogOpen()) {
        return;
    }
    Ov004_SetScreen(Ov004_CloseWarpStep2);
}
