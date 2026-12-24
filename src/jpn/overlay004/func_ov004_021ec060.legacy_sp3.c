#include "ov004_wifi.h"

void Ov004_HandleAossSearchAnswer(void) {
    if (Ov004_GetBarResult() != 0) {
        return;
    }
    Ov004_LockButtonBar();
    Ov004_SetScreen(Ov004_CancelAossSearch);
}
