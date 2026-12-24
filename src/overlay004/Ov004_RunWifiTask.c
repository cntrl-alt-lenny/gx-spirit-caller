#include "ov004_wifi_task.h"

extern void (*gOv004_WifiStates[])(WifiTask *task);

/* Runs the function of the state, and looks for an error of the library. */
void Ov004_RunWifiTask(WifiTask *task) {
    gOv004_WifiStates[task->state](task);
    if (task->state < WIFI_ERROR) {
        if (func_0203268c() != 0) {
            if (func_0203353c(func_0203268c()) != 0) {
                if (func_0203354c(func_0203268c()) == 1) {
                    Ov004_ShowFriendError(task);
                } else {
                    SetState(task, WIFI_ERROR);
                }
            }
        }
    }
    task->frame++;
}
