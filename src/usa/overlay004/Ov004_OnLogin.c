#include "ov004_wifi_task.h"

void Ov004_OnLogin(int profileId) {
    Ov004_GetWifiTask()->isLoginDone = 1;
}
