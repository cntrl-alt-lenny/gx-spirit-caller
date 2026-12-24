#include "ov004_wifi_task.h"

void Ov004_SaveUserInfo(WifiTask *task) {
    TakeIsNew(task);
    func_020336b8(func_0203268c());
    Ov004_SaveWifiData(task, SAVE_USER_INFO);
    SetState(task, WIFI_USER_INFO_SAVED);
}
