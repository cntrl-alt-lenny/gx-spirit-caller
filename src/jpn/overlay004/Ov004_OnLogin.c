#include "ov004_wifi_task.h"

void Ov004_OnLogin(void) {
    Ov004_GetWifiTask()->isLoginDone = 1;
}
