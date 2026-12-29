#include "../game/wcm_state.h"
#include "../game/alarm_ops.h"
#include "../game/wireless_scan.h"
#include <nitro/os_irq.h>
#include "../game/alarm.h"
#include "../game/library_objects.h"

extern void OS_SetAlarm(Alarm *alarm, unsigned long long delay, void (*handler)(void *),
    void *arg);

/* Starts the wait for the next keep-alive frame again; without a connection it only stops it. */
void WCMi_ResetKeepAliveAlarm(void) {
    int irq = OS_DisableIrq();

    Os_CancelAlarm((Alarm *)gWcmWork->keepAliveAlarm);
    if (gWcmWork->phase == WCM_PHASE_CONNECTED) {
        OS_SetAlarm((Alarm *)gWcmWork->keepAliveAlarm, WCM_KEEP_ALIVE_TICKS, WcmKeepAliveAlarm, 0);
    }
    OS_RestoreIrq(irq);
}
