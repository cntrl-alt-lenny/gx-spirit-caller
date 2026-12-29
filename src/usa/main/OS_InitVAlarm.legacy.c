#include "../game/alarm_ops.h"
#include <nitro/os_irq.h>

extern unsigned short gOsVAlarmAvailable;
extern unsigned long long data_021a6608;
extern int data_021a6604, data_021a6600;

void OS_InitVAlarm(void) {
    if (gOsVAlarmAvailable) {
        return;
    }
    gOsVAlarmAvailable = 1;
    data_021a6608 = 0;
    OS_DisableIrqMask(4);
    data_021a6604 = 0;
    data_021a6600 = 0;
}
