#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_FadeOutUsbGrant(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    Ov004_CloseButtonBar();
    if (gOv004_UsbGrantResult == 2 || gOv004_UsbGrantResult == 3) {
        Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_SetScreen(Ov004_LeaveUsbGrant);
}
