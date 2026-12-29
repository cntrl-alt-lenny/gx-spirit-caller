#include "ov004_wifi.h"

void Ov004_WaitForWarpDoneFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_SetScreen(Ov004_RunWarpDone);
}
