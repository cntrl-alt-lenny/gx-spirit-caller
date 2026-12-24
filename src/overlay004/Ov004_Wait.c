#include "ov004_wifi_task.h"

void Ov004_Wait(WifiTask *task) {
    TakeIsNew(task);
    if (task->frame < task->waitFrames) {
        return;
    }
    SetState(task, task->nextState);
}
