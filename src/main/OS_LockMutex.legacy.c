#include <nitro/os_irq.h>
#include <nitro/os_thread.h>

extern void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex);
extern void OS_SleepThread(void *queue);
extern OSThreadInfo gOsThreadInfo;

/* Waits until the mutex is free. The thread that holds it may lock it again: count says how
 * often. */
void OS_LockMutex(OSMutex *mutex) {
    int irq;
    OSThread *thread;

    irq = OS_DisableIrq();
    thread = gOsThreadInfo.current;
    for (;;) {
        if (mutex->thread == NULL) {
            mutex->thread = thread;
            mutex->count++;
            OSi_EnqueueTail(thread, mutex);
            break;
        }
        if (mutex->thread == thread) {
            mutex->count++;
            break;
        }
        thread->wantedMutex = mutex;
        OS_SleepThread(&mutex->waiting);
        thread->wantedMutex = NULL;
    }
    OS_RestoreIrq(irq);
}
