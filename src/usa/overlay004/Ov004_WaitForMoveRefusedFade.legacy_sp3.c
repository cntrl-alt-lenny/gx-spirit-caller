#include "ov004_wifi.h"

void Ov004_WaitForMoveRefusedFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsMoveEnded() == 0) {
        return;
    }
    Ov004_SetScreen(Ov004_RunMoveRefused);
}
