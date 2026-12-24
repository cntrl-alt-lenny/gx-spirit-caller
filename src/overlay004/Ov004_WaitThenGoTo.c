#include "ov004_wifi_task.h"

void Ov004_WaitThenGoTo(WifiTask *task, int state, int frames) {
    task->nextState = state;
    task->waitFrames = frames;
    SetState(task, WIFI_WAIT);
}
