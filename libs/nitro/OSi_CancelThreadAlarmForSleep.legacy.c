#include <nitro/os_thread.h>

#include "game/alarm.h"

extern void Os_CancelAlarm(Alarm *alarm); /* takes an alarm out of the list */

/* Cancels the alarm that would wake a sleeping thread, if it has one. */
void OSi_CancelThreadAlarmForSleep(OSThread *thread) {
    Alarm *alarm = thread->sleepAlarm;

    if (alarm != NULL) {
        Os_CancelAlarm(alarm);
    }
}
