/* SOCLi_CommandPacketHandler: worker thread. Peek a task, run it, then take it off the queue
 * and deliver its result with interrupts off. A null task ends the thread. The
 * loop never exits at the bottom, so the epilogue after it (0x0206be1c) is
 * unreachable. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct QueueLink {
    void *head;
    void *f04;
} QueueLink;

typedef struct Queue {
    QueueLink send;
    QueueLink receive;
    void **buffer;
    int capacity;
    int first;
    int count;
} Queue;

typedef struct Result {
    char pad[0x6c];
    void *value;
} Result;

typedef struct Task Task;
struct Task {
    void *(*run)(Task *);
    Result *result;
    Queue *reply;
};
extern int OS_ReadMessage(Queue *q, void **out, int flagarg);
extern void SOCLi_FreeCommandPacket(Task *packet);

void SOCLi_CommandPacketHandler(Queue *queue) {
    Task *task;
    int irq;
    void *result;

    do {
        OS_ReadMessage(queue, (void **)&task, 1);
        if (task == 0) {
            return;
        }
        result = task->run(task);
        irq = OS_DisableIrq();
        OS_DisableScheduler();
        OS_ReceiveMessage(queue, 0, 0);
        if (task->result != 0) {
            task->result->value = result;
        }
        if (task->reply != 0) {
            OS_SendMessage(task->reply, result, 0);
        }
        SOCLi_FreeCommandPacket(task);
        OS_EnableScheduler();
        OS_RestoreIrq(irq);
    } while (1);
}
