#include "nitro/os_thread.h"

#include <nitro/os_irq.h>

#include "../game/message_queues.h"

#include <nitro/os_sync.h>

int OS_SendMessage(void *storage, void *message, int flags) {
    OSMessageQueue *q = storage;
    int saved = OS_DisableIrq();

    if (q->capacity <= q->used) {
        int block = flags & 1;

        for (;;) {
            if (block == 0) {
                OS_RestoreIrq(saved);
                return 0;
            }
            OS_SleepThread(q);
            if (q->capacity > q->used) {
                break;
            }
        }
    }
    q->slots[(q->first + q->used) % q->capacity] = message;
    q->used = q->used + 1;
    OS_WakeupThread(&q->recvQueue);
    OS_RestoreIrq(saved);
    return 1;
}
