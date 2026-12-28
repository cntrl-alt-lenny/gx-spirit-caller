/* cur has to be read before the first test to match. */
#include <nitro/os_irq.h>

extern char gOsThreadInfo[];
#include <nitro/os_thread.h>
extern void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex);

int OS_TryLockMutex(OSMutex *o) {
    int irq = OS_DisableIrq();
    int ret;
    OSThread *cur = *(OSThread **)(gOsThreadInfo + 0x4);
    if (o->thread == 0) {
        o->thread = cur;
        o->count = o->count + 1;
        OSi_EnqueueTail(cur, o);
        ret = 1;
    } else if (o->thread == cur) {
        o->count = o->count + 1;
        ret = 1;
    } else {
        ret = 0;
    }
    OS_RestoreIrq(irq);
    return ret;
}
