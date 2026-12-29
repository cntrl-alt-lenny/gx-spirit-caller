#include "ov004_wifi.h"

void Ov004_LeaveTestFailed(void) {
    int value;

    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_CloseTopMessage();
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_GetScreenArgs(0, &value);
    if (value != 0) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreenArgs(0, 0);
        Ov004_SetSlotSettingsOrigin(0);
        Ov004_SetScreen(Ov004_OpenSlotSettings);
    }
}
