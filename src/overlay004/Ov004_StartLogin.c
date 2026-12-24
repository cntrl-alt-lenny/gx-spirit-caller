#include "ov004_wifi_task.h"

void Ov004_StartLogin(WifiTask *task) {
    TakeIsNew(task);
    SetState(task, func_02033390(func_0203268c()) == 1 ? WIFI_WAIT_FOR_LOGIN : WIFI_ERROR);
}
