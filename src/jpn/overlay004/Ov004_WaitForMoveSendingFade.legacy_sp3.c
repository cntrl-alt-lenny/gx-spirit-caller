#include "ov004_wifi.h"

void Ov004_WaitForMoveSendingFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_SetMoveCallback(Ov004_HandleMoveSendingEvent);
    Ov004_SetScreen(Ov004_RunMoveSending);
}
