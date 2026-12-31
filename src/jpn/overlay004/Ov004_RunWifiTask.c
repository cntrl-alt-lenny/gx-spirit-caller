#include "ov004_wifi_task.h"

/* Runs the function of the state, and looks for an error of the library. */
void Ov004_RunWifiTask(TaskNode *node) {
    WifiTask *task = (WifiTask *)node; /* node is the first member */

    /* The original makes one indirect call for every state. On ARM the unused handlers
     * ignore the task in r0 and the caller ignores the status returned in r0 by poll handlers. */
    gOv004_WifiStates[task->state].run(task);
    if (task->state < WIFI_ERROR) {
        if (Wifi_GetSession() != 0) {
            if (Wifi_GetError(Wifi_GetSession()) != 0) {
                if (Wifi_GetErrorType(Wifi_GetSession()) == 1) {
                    Ov004_ShowFriendError(task);
                } else {
                    SetState(task, WIFI_ERROR);
                }
            }
        }
    }
    task->frame++;
}
