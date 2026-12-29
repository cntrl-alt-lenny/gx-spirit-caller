#include "ov004_wifi.h"

void Ov004_LeaveChangesSaved(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_CloseTopMessage();
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
    Ov004_SetScreen(Ov004_OpenConnectionMenu);
}
