#include "../game/power.h"
#include "ov004_wifi.h"
#include <nitro/os_time.h>

void Ov004_PowerOffAfterErase(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    OS_SpinWait(0x1000000);
    PM_ForceToPowerOff();
}
