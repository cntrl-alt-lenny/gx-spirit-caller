#include "ov004_wifi.h"

void Ov004_WaitForWarpStep1Fade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_StartWarp();
    Ov004_EnterButtonBar(UI_BAR_CANCEL);
    Ov004_SetScreen(Ov004_WaitForWarpStep1Bar);
}
