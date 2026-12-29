#include "../game/alarm.h"
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

typedef unsigned long long u64;
extern void OSi_InsertAlarm(Alarm *alarm, u64 time);
extern void OS_HaltForever(void);

void OS_SetAlarm(Alarm *alarm, u64 delay, void (*handler)(void *), void *arg) {
    int irq;

    if (alarm == 0 || alarm->handler != 0) {
        OS_HaltForever();
    }
    irq = OS_DisableIrq();
    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, delay + OS_GetTick());
    OS_RestoreIrq(irq);
}
