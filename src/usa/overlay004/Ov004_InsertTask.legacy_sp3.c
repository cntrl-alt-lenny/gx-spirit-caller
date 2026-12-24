#include "ov004_wifi.h"

/* Adds a task behind the others of its priority. With `ownsArg` the argument is freed with it. */
UiTask *Ov004_InsertTask(int list, UiTaskFunc func, void *arg, u8 priority, u8 ownsArg) {
    UiTask *task;
    UiTask *next;
    u32 mask;

    task = Ov004_TakeFromPool(gOv004_TaskLists[list].pool);
    task->func = func;
    task->arg = arg;
    task->priority = priority;
    task->ownsArg = ownsArg;
    mask = OS_DisableIrqMask(IRQ_VBLANK);
    for (next = gOv004_TaskLists[list].first.next;; next = next->next) {
        if (priority < next->priority) {
            Ov004_InsertNode(next, task);
            break;
        }
    }
    OS_EnableIrqMask(mask);
    return task;
}
