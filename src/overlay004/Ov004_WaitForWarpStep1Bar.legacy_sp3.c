#include "ov004_wifi.h"

void Ov004_WaitForWarpStep1Bar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunWarpStep1);
}
