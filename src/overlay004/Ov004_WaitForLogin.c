#include "ov004_wifi_task.h"

void Ov004_WaitForLogin(WifiTask *task) {
    TakeIsNew(task);
    if (task->isLoginDone == 0) {
        return;
    }
    if (Wifi_IsUserRecordDirty(Wifi_GetSession()) != 0) {
        SetState(task, WIFI_SAVE_USER_INFO);
        return;
    }
    Ov004_GoOnAfterLogin(task);
}
