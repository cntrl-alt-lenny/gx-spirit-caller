/* The copies through f80 and f04 are needed: the original stores, then reloads. */
#include <nitro/os_irq.h>

extern void OSi_RescheduleThread(void);
#include <nitro/os_thread.h>

extern OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);

void OS_WakeupThread(OSThreadQueue *c) {
    int irq = OS_DisableIrq();
    if (c->head != 0) {
        while (c->head != 0) {
            OSThread *n = OSi_RemoveLinkFromQueue(c);
            n->state = 1;
            n->queue = 0;
            n->next = 0;
            n->prev = n->next;
        }
        c->tail = 0;
        c->head = c->tail;
        OSi_RescheduleThread();
    }
    OS_RestoreIrq(irq);
}
