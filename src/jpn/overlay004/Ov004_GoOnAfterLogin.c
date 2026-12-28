#include "ov004_wifi_task.h"

#define NAME_REFUSED 2

void Ov004_GoOnAfterLogin(WifiTask *task) {
    int isNameAccepted = Wifi_GetSession()->nameState != NAME_REFUSED;

    SetState(task, isNameAccepted ? WIFI_UPDATE_FRIENDS : WIFI_NAME_REFUSED);
}
