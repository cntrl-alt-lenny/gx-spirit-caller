/* current has to be read before the first test to match. */
#include <nitro/os_irq.h>
#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;
extern void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex);

int OS_TryLockMutex(OSMutex *mutex) {
    int irq = OS_DisableIrq();
    int locked;
    OSThread *current = gOsThreadInfo.current;
    if (mutex->thread == 0) {
        mutex->thread = current;
        mutex->count = mutex->count + 1;
        OSi_EnqueueTail(current, mutex);
        locked = 1;
    } else if (mutex->thread == current) {
        mutex->count = mutex->count + 1;
        locked = 1;
    } else {
        locked = 0;
    }
    OS_RestoreIrq(irq);
    return locked;
}
