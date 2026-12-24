#include "ov004_wifi.h"

void Ov004_FreeTask(int list, UiTask *task) {
    if (task->ownsArg) {
        Ov004_FreeAndClear(&task->arg);
    }
    Ov004_RemoveNode(&task->prev);
    Ov004_ReturnToPool(gOv004_TaskLists[list].pool, task);
}
