#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;

/* Lets the other threads of the same priority run first: puts the thread that runs behind the last
 * of them in the list. */
void OS_YieldThread(void) {
    OSThread *self = gOsThreadInfo.current;
    OSThread *beforeSelf;
    OSThread *lastEqual;
    int equalCount;
    int irq;
    OSThread *cur;
    OSThread *prev;

    beforeSelf = NULL;
    lastEqual = NULL;
    equalCount = 0;
    irq = OS_DisableIrq();
    cur = gOsThreadInfo.list;
    prev = NULL;
    if (cur != NULL) {
        u32 priority = self->priority;

        do {
            if (cur == self) {
                beforeSelf = prev;
            }
            if (priority == cur->priority) {
                lastEqual = cur;
                equalCount++;
            }
            prev = cur;
            cur = cur->nextInList;
        } while (cur != NULL);
    }
    if (equalCount <= 1 || lastEqual == self) {
        OS_RestoreIrq(irq);
        return;
    }
    if (beforeSelf == NULL) {
        gOsThreadInfo.list = self->nextInList;
    } else {
        beforeSelf->nextInList = self->nextInList;
    }
    self->nextInList = lastEqual->nextInList;
    lastEqual->nextInList = self;
    OSi_RescheduleThread();
    OS_RestoreIrq(irq);
}
