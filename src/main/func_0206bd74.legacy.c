/* func_0206bd74: worker thread. Peek a task, run it, then take it off the queue
 * and deliver its result with interrupts off. A null task ends the thread. The
 * loop never exits at the bottom, so the epilogue after it (0x0206be1c) is
 * unreachable. */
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
extern int func_02092388(Queue *q, void **out, int flags);
extern int func_020924c0(Queue *q, void **out, int flags);
extern int func_0209256c(Queue *q, void *message, int flags);
extern void func_0206bf60(Task *task);
void func_0206bd74(Queue *queue)
{
    Task *task;
    int irq;
    void *result;
    do {
        func_02092388(queue, (void **)&task, 1);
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
        func_0206bf60(task);
        func_02091690();
        OS_RestoreIrq(irq);
    } while (1);
}
