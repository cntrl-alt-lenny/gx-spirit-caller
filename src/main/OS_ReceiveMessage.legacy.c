/* OS_ReceiveMessage: OS_ReceiveMessage-style ring-buffer pop. If empty and
 * non-blocking, bail with 0. If empty and blocking, sleep on the thread
 * queue at q+8 until a message arrives. Otherwise (or once available),
 * hand back q->f_10[q->f_18] via out, advance f_18 with wraparound,
 * decrement the count, notify via OS_WakeupThread, and return 1.
 */
#include <nitro/os_irq.h>

typedef struct {
    char _pad0[0x10];
    void **f_10;
    int f_14;
    int f_18;
    int f_1c;
} queue_t;

extern void OS_SleepThread(void *threadQueue);
extern void OS_WakeupThread(queue_t *q);

int OS_ReceiveMessage(queue_t *q, void **out, int flags) {
    int saved = OS_DisableIrq();

    if (q->f_1c == 0) {
        int block = flags & 1;
        void *tq = (char *)q + 8;

        for (;;) {
            if (block == 0) {
                OS_RestoreIrq(saved);
                return 0;
            }
            OS_SleepThread(tq);
            if (q->f_1c != 0) {
                break;
            }
        }
    }
    if (out != 0) {
        *out = q->f_10[q->f_18];
    }
    q->f_18 = (q->f_18 + 1) % q->f_14;
    q->f_1c = q->f_1c - 1;
    OS_WakeupThread(q);
    OS_RestoreIrq(saved);
    return 1;
}
