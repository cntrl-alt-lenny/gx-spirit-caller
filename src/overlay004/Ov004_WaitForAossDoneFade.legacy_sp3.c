#include "ov004_wifi.h"

void Ov004_WaitForAossDoneFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_SetScreen(Ov004_RunAossDone);
}
