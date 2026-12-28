#include "ov004_wifi_task.h"

/* Do the user data belong to this console? */
void Ov004_CheckConsole(WifiTask *task) {
    TakeIsNew(task);
    SetState(task, Wifi_CheckConsole(Wifi_GetSession()) == 1 ? WIFI_ASK_TO_CONNECT
                                                       : WIFI_USER_INFO_DIFFERS);
}
