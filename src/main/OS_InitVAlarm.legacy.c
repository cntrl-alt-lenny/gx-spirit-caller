#include "game/alarm_ops.h"
#include <nitro/os_irq.h>

extern unsigned short gOsVAlarmAvailable;
extern unsigned long long data_021a66e8;
extern int data_021a66e4, data_021a66e0;

void OS_InitVAlarm(void) {
    if (gOsVAlarmAvailable) {
        return;
    }
    gOsVAlarmAvailable = 1;
    data_021a66e8 = 0;
    OS_DisableIrqMask(4);
    data_021a66e4 = 0;
    data_021a66e0 = 0;
}
