#include <nitro/os_irq.h>
#include <nitro/os_time.h>
#include "../game/library_objects.h"

extern void WcmInitOption(void);
extern void WCMi_InitCpsif(void);
extern unsigned int Os_IsTickInitialised(void);
extern unsigned int OS_IsAlarmAvailable(void);
extern void OS_InitAlarm(void);
struct Alarm;
extern void OS_CreateAlarm(struct Alarm *alarm);
extern WcmWork *gWcmWork;

/* Takes over the work area. 0 on success, 6 for a small buffer, 1 when already initialised or the
 * buffer is NULL or not 32-byte aligned. */
int WCM_Init(void *buffer, unsigned int size) {
    int saved = OS_DisableIrq();

    if (gWcmWork != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (buffer == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if ((unsigned int)buffer & 0x1f) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (size < WCM_WORK_MIN_SIZE) {
        OS_RestoreIrq(saved);
        return 6;
    }
    gWcmWork = buffer;
    gWcmWork->phase = WCM_PHASE_INITIALIZED;
    gWcmWork->notifyId = 0;
    gWcmWork->scanPeriod = 0;
    gWcmWork->apListLocked = 0;
    gWcmWork->resetting = 0;
    gWcmWork->aid = 0;
    gWcmWork->connectResult = 0;
    WcmInitOption();
    WCMi_InitCpsif();
    if (Os_IsTickInitialised() == 0) {
        OS_InitTick();
    }
    if (OS_IsAlarmAvailable() == 0) {
        OS_InitAlarm();
    }
    OS_CreateAlarm((struct Alarm *)gWcmWork->keepAliveAlarm);
    OS_RestoreIrq(saved);
    return 0;
}
