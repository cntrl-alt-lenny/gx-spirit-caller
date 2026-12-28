#include <nitro/os_irq.h>

extern unsigned int gOsSchedulerLockCount;

unsigned int OS_DisableScheduler(void) {
    unsigned int prev;          /* leave UNINITIALISED — C-9 trick */
    int saved = OS_DisableIrq();
    unsigned int v = gOsSchedulerLockCount;
    if (v < 0xffffffffu) {
        prev = v;
        gOsSchedulerLockCount = v + 1;
    }
    OS_RestoreIrq(saved);
    return prev;
}
