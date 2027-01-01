#include "ov004_wifi.h"

void Ov004_WaitForConnectionMenuBar(void) {
    if (Ov004_GetBarResult() == UI_BAR_SLIDING) {
        return;
    }
    if (Ov004_IsStepBarMoving() == 1) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunConnectionMenu);
}
