#include "ov004_wifi_task.h"

/* Waits for the dialog. */
void Ov004_WaitThenLeave(WifiTask *task) {
    TakeIsNew(task);
    if (IsDialogOpen() != 0) {
        return;
    }
    SetState(task, WIFI_LEAVE);
}
