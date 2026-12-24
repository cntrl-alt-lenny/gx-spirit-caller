#include "ov004_wifi.h"

void Ov004_WaitForMoveFailedBar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    if (Ov004_IsMoveEnded() == 0) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunMoveFailed);
}
