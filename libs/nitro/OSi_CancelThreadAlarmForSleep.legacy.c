#include <nitro/os_thread.h>

extern void func_020933bc(void *alarm); /* takes an alarm out of the list */

/* Cancels the alarm that would wake a sleeping thread, if it has one. */
void OSi_CancelThreadAlarmForSleep(OSThread *thread) {
    void *alarm = thread->sleepAlarm;

    if (alarm != NULL) {
        func_020933bc(alarm);
    }
}
