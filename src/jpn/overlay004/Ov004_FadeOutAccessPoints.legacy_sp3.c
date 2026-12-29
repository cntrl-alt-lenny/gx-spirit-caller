#include "ov004_wifi.h"

void Ov004_FadeOutAccessPoints(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (gOv004_AccessPoints->confirmed != 0) {
        Ov004_CloseButtonBar();
    } else {
        Ov004_LockButtonBar();
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS | UI_BG3, 8);
    Ov004_SetScreen(Ov004_LeaveAccessPoints);
}
