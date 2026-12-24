#include "ov004_wifi.h"

void Ov004_CloseConnectionMenu(void) {
    if (gOv004_ConnectionMenu->outcome == 2) {
        Ov004_CloseStepBar();
    }
    Ov004_LockButtonBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutConnectionMenu);
}
