#include "ov004_wifi.h"

void Ov004_WaitForSystemInfoBar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunSystemInfo);
}
