#include "ov004_wifi.h"

void Ov004_FadeOutEraseDone(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_ALL_PLANES, 64);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_ALL_PLANES, 0x40);
    Ov004_SetScreen(Ov004_PowerOffAfterErase);
}
