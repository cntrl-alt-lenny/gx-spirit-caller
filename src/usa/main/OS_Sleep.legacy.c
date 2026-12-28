#include "../game/alarm.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

/* The clock of OS_GetTick runs at 33514 / 64 ticks per millisecond. */
#define MILLISECONDS_TO_TICKS(ms) (((u64)(ms) * 33514) >> 6)

struct Alarm;
extern void OS_CreateAlarm(struct Alarm *alarm);
extern void OS_SetAlarm(Alarm *alarm, u64 delay, void (*handler)(void *), void *arg);
extern void OSi_SleepAlarmCallback(void *arg);
extern OSThread **gOsCurrentThreadPtr;

/* Lets the thread wait; delay is in milliseconds. */
void OS_Sleep(unsigned int delay) {
    Alarm alarm;
    OSThread *thread; /* OSi_SleepAlarmCallback clears it */
    int irq;

    OS_CreateAlarm(&alarm);
    thread = *gOsCurrentThreadPtr;
    irq = OS_DisableIrq();
    thread->sleepAlarm = &alarm;
    OS_SetAlarm(&alarm, MILLISECONDS_TO_TICKS(delay), OSi_SleepAlarmCallback, &thread);
    while (thread != NULL) {
        OS_SleepThread(NULL);
    }
    OS_RestoreIrq(irq);
}
