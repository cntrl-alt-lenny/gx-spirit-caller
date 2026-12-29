#include "../game/system_start.h"
#include <nitro/os_sync.h>
#include "../game/scheduler_lock.h"
#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;
extern OSThread **gOsCurrentThreadPtr;
extern void (*gOsSwitchThreadCallback)(OSThread *, OSThread *);
extern OSThread *OS_SelectThread(void);
extern int OS_SaveContext(OSThread *);
extern void OS_LoadContext(OSThread *);

void OSi_RescheduleThread(void) {
    OSThreadInfo *scheduler;
    OSThread *old;
    OSThread *next;

    if (gOsSchedulerLockCount != 0) {
        return;
    }
    scheduler = &gOsThreadInfo;
    if (scheduler->switchBlocked != 0 || OS_GetProcMode() == 0x12) {
        scheduler->switchPending = 1;
        return;
    }
    old = *gOsCurrentThreadPtr;
    next = OS_SelectThread();
    if (old == next) {
        return;
    }
    if (next == 0) {
        return;
    }
    if (old->state != OS_THREAD_ENDED && OS_SaveContext(old) != 0) {
        return;
    }
    if (gOsSwitchThreadCallback != 0) {
        gOsSwitchThreadCallback(old, next);
    }
    if (scheduler->onSwitch != 0) {
        scheduler->onSwitch(old, next);
    }
    gOsThreadInfo.current = next;
    OS_LoadContext(next);
}
