#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    char _pad0[0x64];
    unsigned int flag_64;
    char _pad1[0x78 - 0x68];
    void *owner_78;
} item_t;

extern void **gOsCurrentThreadPtr;
extern void OSi_InsertLinkToQueue(void *queue, void *item);

void OS_SleepThread(void *q) {
    int saved = OS_DisableIrq();
    item_t *item = (item_t *)*gOsCurrentThreadPtr;
    if (q != 0) {
        item->owner_78 = q;
        OSi_InsertLinkToQueue(q, item);
    }
    item->flag_64 = 0;
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}
