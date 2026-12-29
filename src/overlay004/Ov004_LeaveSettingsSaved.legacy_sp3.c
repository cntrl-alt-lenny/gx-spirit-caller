#include "ov004_wifi.h"

void Ov004_LeaveSettingsSaved(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
    Ov004_SetScreen(Ov004_OpenConnectionTest);
}
