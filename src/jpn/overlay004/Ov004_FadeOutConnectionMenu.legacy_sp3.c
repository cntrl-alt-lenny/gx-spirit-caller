#include "ov004_wifi.h"

void Ov004_FadeOutConnectionMenu(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (gOv004_ConnectionMenu->outcome == 1) {
        if (gOv004_ConnectionMenuItem == 3 || Ov004_GetProfile()->data.status != 0xff) {
            Ov004_CloseButtonBar();
        }
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_SetScreen(Ov004_LeaveConnectionMenu);
}
