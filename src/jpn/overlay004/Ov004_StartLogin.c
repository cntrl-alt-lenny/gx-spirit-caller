#include "ov004_wifi_task.h"

void Ov004_StartLogin(WifiTask *task) {
    TakeIsNew(task);
    SetState(task, Wifi_StartLogin(func_02032638()) == 1 ? WIFI_WAIT_FOR_LOGIN : WIFI_ERROR);
}
