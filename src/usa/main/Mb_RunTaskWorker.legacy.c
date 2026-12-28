#include <nitro/os_irq.h>
#include <nitro/os_thread.h>

#include "../game/download_play.h"

extern int OS_GetThreadPriority(OSThread *thread);
extern int OS_SetThreadPriority(OSThread *thread, u32 priority);
extern void OS_SleepThread(void *q);
extern void OS_ExitThread(void);

/* The loading thread: runs the queued tasks one by one, at the priority of each, and ends after
 * the worker's lastTask. */
void Mb_RunTaskWorker(void *memory) {
    MbWorker *worker = memory;
    MbTask *task;
    int irq;
    int doneIrq;
    void (*done)(MbTask *task);
    unsigned int current;
    unsigned int desired;

    for (;;) {
        irq = OS_DisableIrq();
        while (worker->head == 0) {
            OS_SetThreadPriority((OSThread *)worker, 0);
            OS_SleepThread(0);
        }
        task = worker->head;
        worker->head = worker->head->next;
        OS_SetThreadPriority((OSThread *)worker, task->priority);
        OS_RestoreIrq(irq);
        if (task->run != 0) {
            task->run(task);
        }
        doneIrq = OS_DisableIrq();
        done = task->done;
        current = OS_GetThreadPriority((OSThread *)worker);
        if (worker->head == 0) {
            desired = 0;
        } else if (current < worker->head->priority) {
            desired = worker->head->priority;
        } else {
            desired = current;
        }
        if (desired != current) {
            OS_SetThreadPriority((OSThread *)worker, desired);
        }
        task->next = 0;
        task->isQueued = 0;
        if (done != 0) {
            done(task);
        }
        if (task == &worker->lastTask) {
            break;
        }
        OS_RestoreIrq(doneIrq);
    }
    OS_ExitThread();
}
