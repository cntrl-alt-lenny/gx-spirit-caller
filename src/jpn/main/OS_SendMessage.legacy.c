#include <nitro/os_irq.h>

typedef struct Container {
    void *head;
    void *f04;
} Container;

typedef struct Queue {
    Container send;
    Container receive;
    void **buffer;
    int capacity;
    int first;
    int count;
} Queue;

extern void OS_SleepThread(void *q);
extern void OS_WakeupThread(Container *c);

int OS_SendMessage(Queue *q, void *message, int flags) {
    int saved = OS_DisableIrq();

    if (q->capacity <= q->count) {
        int block = flags & 1;

        for (;;) {
            if (block == 0) {
                OS_RestoreIrq(saved);
                return 0;
            }
            OS_SleepThread(q);
            if (q->capacity > q->count) {
                break;
            }
        }
    }
    q->buffer[(q->first + q->count) % q->capacity] = message;
    q->count = q->count + 1;
    OS_WakeupThread(&q->receive);
    OS_RestoreIrq(saved);
    return 1;
}
