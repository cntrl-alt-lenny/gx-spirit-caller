#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    int *head;
    char pad[0x10c - 4];
    int queue[2];
    unsigned int flags;
} Core;

extern Core data_021a84c0;

int CARDi_WaitAsync(void) {
    Core *const p = &data_021a84c0;
    int irq = OS_DisableIrq();
    if (p->flags & 4) {
        do {
            OS_SleepThread(p->queue);
        } while (p->flags & 4);
    }
    OS_RestoreIrq(irq);
    if (*p->head == 0) {
        return 1;
    }
    return 0;
}
