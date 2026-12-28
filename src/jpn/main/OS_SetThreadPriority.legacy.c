#include <nitro/os_irq.h>
#include <nitro/os_thread.h>

extern void OSi_InsertThreadToList(OSThread *thread);
extern void OSi_RescheduleThread(void);
extern OSThreadInfo gOsThreadInfo;
extern OSThread gOsIdleThread;

/* The list is sorted by priority, so a thread whose priority changes is taken out and put in again.
 * Returns 0 when it is not in the list or is the idle thread, else 1. */
int OS_SetThreadPriority(OSThread *thread, u32 priority) {
    OSThread *cur = gOsThreadInfo.list;
    OSThread *prev = NULL;
    int irq = OS_DisableIrq();

    while (cur != NULL && cur != thread) {
        prev = cur;
        cur = cur->nextInList;
    }

    if (cur == NULL || cur == &gOsIdleThread) {
        OS_RestoreIrq(irq);
        return 0;
    }

    if (cur->priority != priority) {
        if (prev == NULL) {
            gOsThreadInfo.list = thread->nextInList;
        } else {
            prev->nextInList = thread->nextInList;
        }
        thread->priority = priority;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }

    OS_RestoreIrq(irq);
    return 1;
}
