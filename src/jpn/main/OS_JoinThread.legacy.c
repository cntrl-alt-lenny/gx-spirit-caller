#include <nitro/os_irq.h>
#include <nitro/os_thread.h>

extern void OS_SleepThread(void *queue);

/* Waits until the thread has ended. */
void OS_JoinThread(OSThread *thread) {
    int irq = OS_DisableIrq();

    if (thread->state != OS_THREAD_ENDED) {
        OS_SleepThread(&thread->joiners);
    }
    OS_RestoreIrq(irq);
}
