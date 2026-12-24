#include "ov004_wifi.h"
#include <nitro/os_time.h>

extern int PM_ForceToPowerOff(void);

void Ov004_PowerOffAfterErase(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    OS_SpinWait(0x1000000);
    PM_ForceToPowerOff();
}
