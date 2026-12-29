#include "ov004_wifi.h"

void Ov004_WaitForTestFailedFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_OK);
    Ov004_SetScreen(Ov004_WaitForTestFailedBar);
}
