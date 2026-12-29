#include "../game/irq_control.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

/* The alarm of OS_Sleep rings: clears its thread variable, which ends the wait, and wakes the
 * thread. */
void OSi_SleepAlarmCallback(void *arg) {
    OSThread **sleeper = arg; /* the thread variable */
    OSThread *thread = *sleeper;

    *sleeper = NULL;
    thread->sleepAlarm = NULL;
    OS_WakeupThreadDirect(thread);
}
