/* OS_ReceiveMessage: OS_ReceiveMessage-style ring-buffer pop. If empty and
 * non-blocking, bail with 0. If empty and blocking, sleep on the thread
 * queue at q+8 until a message arrives. Otherwise (or once available),
 * hand back q->slots[q->first] via out, advance first with wraparound,
 * decrement the count, notify via OS_WakeupThread, and return 1.
 */
#include <nitro/os_irq.h>

#include <nitro/os_message.h>

extern void OS_SleepThread(void *threadQueue);
extern void OS_WakeupThread(OSThreadQueue *q);

int OS_ReceiveMessage(OSMessageQueue *q, void **out, int flags) {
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
