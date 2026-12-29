#include "ov004_wifi.h"

void Ov004_WaitForUsbGrantFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_BACK);
    Ov004_SetScreen(Ov004_WaitForUsbGrantBar);
}
