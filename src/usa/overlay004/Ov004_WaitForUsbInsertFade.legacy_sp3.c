#include "ov004_wifi.h"

void Ov004_WaitForUsbInsertFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_BACK_OK_2);
    Ov004_SetScreen(Ov004_WaitForUsbInsertBar);
}
