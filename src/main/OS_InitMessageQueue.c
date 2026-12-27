/* The volatile access preserves a second read of the queue. */
struct V92614 {
    volatile int f0, f4, f8, f12;
    void *volatile f16;
    volatile int f20, f24, f28;
};

void OS_InitMessageQueue(void *storage, void *messages, int capacity) {
    struct V92614 *queue = storage;

    queue->f4 = 0;
    queue->f0 = queue->f4;
    queue->f12 = 0;
    queue->f8 = queue->f12;
    queue->f16 = messages;
    queue->f20 = capacity;
    queue->f24 = 0;
    queue->f28 = 0;
}
