#include "ov004_wifi.h"

void Ov004_WaitForConnectionTestFadeOut(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_SetScreen(Ov004_LeaveConnectionTest);
}
