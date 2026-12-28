#include <nitro/os_irq.h>

extern unsigned short gOsAlarmAvailable;
#include "../game/alarm.h"
extern void Os_ReserveTimer(int bit);

void OS_InitAlarm(void) {
    unsigned short *p = &gOsAlarmAvailable;
    if (*p != 0) {
        return;
    }
    *p = 1;
    Os_ReserveTimer(1);
    gOSi_AlarmQueue.head = 0;
    gOSi_AlarmQueue.tail = 0;
    OS_DisableIrqMask(0x10);
}
