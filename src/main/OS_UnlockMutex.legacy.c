#include <nitro/os_thread.h>
#include <nitro/os_irq.h>


extern void OSi_DequeueItem(OSThread *thread, OSMutex *mutex);
extern void OS_WakeupThread(OSThreadQueue *c);
extern OSThreadInfo gOsThreadInfo;

void OS_UnlockMutex(OSMutex *mutex) {
    int irq = OS_DisableIrq();
    OSThread *thread = gOsThreadInfo.current;
    if (mutex->thread == thread) {
        mutex->count = mutex->count - 1;
        if (mutex->count == 0) {
            OSi_DequeueItem(thread, mutex);
            mutex->thread = 0;
            OS_WakeupThread(&mutex->waiting);
        }
    }
    OS_RestoreIrq(irq);
}
