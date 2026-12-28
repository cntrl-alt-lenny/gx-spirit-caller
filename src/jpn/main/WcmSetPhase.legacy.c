#include <nitro/os_irq.h>
#include "../game/alarm.h"
#include "../game/library_objects.h"

extern void Os_CancelAlarm(Alarm *alarm);
extern void OS_SetAlarm(Alarm *alarm, unsigned long long delay, void (*handler)(void *),
    void *arg);
extern void WcmKeepAliveAlarm(void *unused);

extern WcmWork *gWcmWork;

/* Changes the phase, unless a fatal error has happened. The keep-alive alarm runs while
 * connected. */
void WcmSetPhase(int phase) {
    int irq = OS_DisableIrq();

    if (gWcmWork->phase == WCM_PHASE_CONNECTED && phase != WCM_PHASE_CONNECTED) {
        Os_CancelAlarm((Alarm *)gWcmWork->keepAliveAlarm);
    }

    if (gWcmWork->phase != WCM_PHASE_FATAL) {
        gWcmWork->phase = phase;
    }

    if (phase == WCM_PHASE_CONNECTED) {
        OS_SetAlarm((Alarm *)gWcmWork->keepAliveAlarm, WCM_KEEP_ALIVE_TICKS, WcmKeepAliveAlarm, 0);
    }

    OS_RestoreIrq(irq);
}
