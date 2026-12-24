#include "ov004_wifi.h"

void Ov004_RunTasks(int list) {
    UiTask *task;
    UiTask *removed;
    int i;

    if (!gOv004_TaskLists[list].enabled) {
        return;
    }
    for (task = gOv004_TaskLists[list].first.next; task != &gOv004_TaskLists[list].last;
         task = task->next) {
        task->func(task, task->arg);
    }
    for (i = 0; i < gOv004_TaskLists[list].capacity; i++) {
        removed = Ov004_TakeFromPool(gOv004_TaskLists[list].removed);
        if (!removed) {
            return;
        }
        Ov004_FreeTask(list, removed);
    }
}
