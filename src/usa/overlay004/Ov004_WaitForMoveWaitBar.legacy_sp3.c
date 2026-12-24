#include "ov004_wifi.h"

void Ov004_WaitForMoveWaitBar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    Ov004_SetScreen(Ov004_RunMoveWait);
}
