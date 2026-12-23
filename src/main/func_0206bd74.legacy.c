/* func_0206bd74: worker thread. Peek a task, run it, then take it off the queue
 * and deliver its result with interrupts off. A null task ends the thread. The
 * loop never exits at the bottom, so the epilogue after it (0x0206be1c) is
 * unreachable. */
typedef struct Container {
    char _pad00[0x08];
    char sub[0x08];
    int *base;
    char _pad14[4];
    int index;
    int count;
} Container;
typedef struct {
    char _pad0[0x10];
    void **f_10;
    int f_14;
    int f_18;
    int f_1c;
} queue_t;
typedef struct QueueLink { void *head; void *f04; } QueueLink;
typedef struct Queue {
    QueueLink send;
    QueueLink receive;
    void **buffer;
    int capacity;
    int first;
    int count;
} Queue;
typedef struct Result { char pad[0x6c]; void *value; } Result;
typedef struct Task Task;
struct Task {
    void *(*run)(Task *);
    Result *result;
    Queue *reply;
};
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern unsigned int func_02091690(void);
extern unsigned int func_020916c8(void);
extern int func_02092388(Container *c, int *out, int flagarg);
extern int func_020924c0(queue_t *q, void **out, int flags);
extern int func_0209256c(Queue *q, void *message, int flags);
extern void func_0206bf60(int a0);
void func_0206bd74(void *queue)
{
    Task *task;
    int irq;
    void *result;
    do {
        func_02092388(queue, (int *)&task, 1);
        if (task == 0)
            return;
        result = task->run(task);
        irq = OS_DisableIrq();
        func_020916c8();
        func_020924c0(queue, 0, 0);
        if (task->result != 0)
            task->result->value = result;
        if (task->reply != 0)
            func_0209256c(task->reply, result, 0);
        func_0206bf60((int)task);
        func_02091690();
        OS_RestoreIrq(irq);
    } while (1);
}
