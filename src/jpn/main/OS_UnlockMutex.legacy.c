#include <nitro/os_thread.h>
#include <nitro/os_irq.h>

typedef struct Container {
    void *head;
    void *f04;
} Container;
/* The IRQ assembly returns the saved mask in r0. */
extern void OSi_DequeueItem(OSThread *thread, OSMutex *mutex);
extern void OS_WakeupThread(Container *c);
extern OSThreadInfo data_021a62f0;

void OS_UnlockMutex(OSMutex *mutex)
{
    int irq = OS_DisableIrq();
    OSThread *thread = data_021a62f0.current;
    if (mutex->thread == thread) {
        mutex->count = mutex->count - 1;
        if (mutex->count == 0) {
            OSi_DequeueItem(thread, mutex);
            mutex->thread = 0;
            OS_WakeupThread((Container *)mutex);
        }
    }
    OS_RestoreIrq(irq);
}
