#include "../game/scheduler_lock.h"
#include <nitro/os_irq.h>


unsigned int OS_EnableScheduler(void) {
    int saved = OS_DisableIrq();
    unsigned int v = 0;
    unsigned int c = gOsSchedulerLockCount;
    if (c != 0) {
        v = c;
        gOsSchedulerLockCount = c - 1;
    }
    OS_RestoreIrq(saved);
    return v;
}
