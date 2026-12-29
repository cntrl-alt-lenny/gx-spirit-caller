#include "ov004_wifi.h"

void Ov004_WaitForWarpStep2Fade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_CANCEL);
    Ov004_SetScreen(Ov004_WaitForWarpStep2Bar);
}
