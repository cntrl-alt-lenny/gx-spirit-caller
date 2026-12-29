#include "ov004_wifi.h"

void Ov004_FadeOutSlotSettings(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS | UI_BG3, 8);
    Ov004_SetScreen(Ov004_LeaveSlotSettings);
}
