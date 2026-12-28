#include <nitro/os_irq.h>

extern unsigned short gOsAlarmAvailable;
extern int gOSi_AlarmQueue[2];
extern void Os_ReserveTimer(int bit);

void OS_InitAlarm(void) {
    unsigned short *p = &gOsAlarmAvailable;
    if (*p != 0) {
        return;
    }
    *p = 1;
    Os_ReserveTimer(1);
    gOSi_AlarmQueue[0] = 0;
    gOSi_AlarmQueue[1] = 0;
    OS_DisableIrqMask(0x10);
}
