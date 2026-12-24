#include "ov004_wifi.h"

void Ov004_WaitForAccessPointSearchDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen()) {
        return;
    }
    Ov004_SetScreen(Ov004_CloseAccessPointSearch);
}
