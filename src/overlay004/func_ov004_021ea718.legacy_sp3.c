#include "ov004_wifi.h"
#include <nitro/os_time.h>

extern int PM_ForceToPowerOff(void);

void func_ov004_021ea718(void) {
    if (func_ov004_021fed24(1)) return;
    if (func_ov004_021fed24(0)) return;
    OS_SpinWait(0x1000000);
    PM_ForceToPowerOff();
}
