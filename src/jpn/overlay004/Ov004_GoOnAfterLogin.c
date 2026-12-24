#include "ov004_wifi_task.h"

#define NAME_REFUSED 2

void Ov004_GoOnAfterLogin(WifiTask *task) {
    int isNameAccepted = func_02032638()->nameState != NAME_REFUSED;

    SetState(task, isNameAccepted ? WIFI_UPDATE_FRIENDS : WIFI_NAME_REFUSED);
}
