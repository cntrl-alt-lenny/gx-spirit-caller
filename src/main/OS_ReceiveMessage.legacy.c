/* Takes the oldest message of the queue and returns 1. If there is none it waits for one, or returns
 * 0 if bit 0 of `flags` is clear. Then wakes the threads that wait to send. */
#include <nitro/os_irq.h>

#include <nitro/os_message.h>

#include <nitro/os_sync.h>

int OS_ReceiveMessage(void *storage, void *message, int flags) {
    OSMessageQueue *q = storage;
    void **out = message;
    int saved = OS_DisableIrq();

    if (q->used == 0) {
        int block = flags & 1;
        void *tq = &q->recvQueue;

        for (;;) {
            if (block == 0) {
                OS_RestoreIrq(saved);
                return 0;
            }
            OS_SleepThread(tq);
            if (q->used != 0) {
                break;
            }
        }
    }
    if (out != 0) {
        *out = q->slots[q->first];
    }
    q->first = (q->first + 1) % q->capacity;
    q->used = q->used - 1;
    OS_WakeupThread(&q->sendQueue);
    OS_RestoreIrq(saved);
    return 1;
}
