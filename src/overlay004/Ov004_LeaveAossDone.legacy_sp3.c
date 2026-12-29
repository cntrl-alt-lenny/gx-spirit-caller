#include "ov004_wifi.h"

void Ov004_LeaveAossDone(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_CloseTopMessage();
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
    Ov004_SetScreenArgs(0, 1);
    Ov004_SetScreen(Ov004_OpenSettingsSaved);
}
