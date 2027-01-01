#include "ov004_wifi.h"

void Ov004_WaitForMoveWaitBar(void) {
    if (Ov004_GetBarResult() == UI_BAR_SLIDING) {
        return;
    }
    Ov004_SetScreen(Ov004_RunMoveWait);
}
