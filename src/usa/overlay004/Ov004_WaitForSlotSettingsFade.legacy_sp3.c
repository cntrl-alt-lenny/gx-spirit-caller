#include "ov004_wifi.h"

void Ov004_WaitForSlotSettingsFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_SetScreen(Ov004_RunSlotSettings);
}
