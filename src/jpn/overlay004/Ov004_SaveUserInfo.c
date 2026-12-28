#include "ov004_wifi_task.h"

void Ov004_SaveUserInfo(WifiTask *task) {
    TakeIsNew(task);
    Wifi_MarkUserRecordSaved(Wifi_GetSession());
    Ov004_SaveWifiData(task, SAVE_USER_INFO);
    SetState(task, WIFI_USER_INFO_SAVED);
}
