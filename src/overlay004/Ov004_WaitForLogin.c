#include "ov004_wifi_task.h"

void Ov004_WaitForLogin(WifiTask *task) {
    TakeIsNew(task);
    if (task->isLoginDone == 0) {
        return;
    }
    if (func_020336a4(func_0203268c()) != 0) {
        SetState(task, WIFI_SAVE_USER_INFO);
        return;
    }
    Ov004_GoOnAfterLogin(task);
}
