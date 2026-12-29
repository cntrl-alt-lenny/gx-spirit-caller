#include "../game/alarm_ops.h"
#include "../game/alarm.h"
#include "../game/irq_callback.h"
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#define REG_TM1CNT (*(volatile unsigned short *)0x04000106)
#define IRQ_TIMER1 0x10

extern void OSi_InsertAlarm(Alarm *alarm, unsigned long long time);
extern void OSi_SetTimer(Alarm *alarm);

/* The interrupt of timer 1: if the first alarm is due, takes it out of the queue and calls its
 * handler. An alarm with a period goes back in. Then sets the timer for the next one. */
void OSi_ArrangeTimer(void) {
    Alarm *alarm;
    void (*handler)(void *);
    unsigned long long now;

    REG_TM1CNT = 0;
    OS_DisableIrqMask(IRQ_TIMER1);
    IRQ_CHECK_FLAGS |= IRQ_TIMER1;
    now = OS_GetTick();
    alarm = gOSi_AlarmQueue.head;
    if (!alarm) {
        return;
    }
    if (now < alarm->time) {
        OSi_SetTimer(alarm);
        return;
    }
    if (!(gOSi_AlarmQueue.head = alarm->next)) {
        gOSi_AlarmQueue.tail = 0;
    } else {
        gOSi_AlarmQueue.head->prev = 0;
    }
    handler = alarm->handler;
    if (alarm->period == 0) {
        alarm->handler = 0;
    }
    if (handler) {
        handler(alarm->arg);
    }
    if (alarm->period != 0) {
        alarm->handler = handler;
        OSi_InsertAlarm(alarm, 0);
    }
    alarm = gOSi_AlarmQueue.head;
    if (alarm) {
        OSi_SetTimer(alarm);
    }
}
