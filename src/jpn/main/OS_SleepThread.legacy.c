#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include <nitro/os_thread.h>

extern void **gOsCurrentThreadPtr;
extern void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *item);

void OS_SleepThread(void *q) {
    int saved = OS_DisableIrq();
    OSThread *item = *gOsCurrentThreadPtr;
    if (q != 0) {
        item->queue = q;
        OSi_InsertLinkToQueue(q, item);
    }
    item->state = 0;
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}
