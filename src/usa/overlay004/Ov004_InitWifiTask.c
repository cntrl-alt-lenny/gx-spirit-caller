#include "../game/ov004_setup_state.h"
#include "ov004_wifi_task.h"

extern int Ov004_GetWifiCallbackValue(void);
#define USER_INFO_ERASED 3

int Ov004_InitWifiTask(WifiTask *task) {
    Ov004_SetWifiTask(task);
    if (Dwc_UpdateConnectionStatus() == INTERNET_CONNECTED) {
        if ((Wifi_GetSession()->flags & SESSION_UPDATE_ENABLED) ? 1 : 0) {
            SetState(task, WIFI_SEARCH_MENU);
        } else {
            SetState(task, WIFI_START_LOGIN);
        }
    } else {
        Ov004_LoadUserInfo(task);
        if (gWifiUserInfoStatus < 0) {
            OS_HaltForever();
            return -1;
        }
        if (gWifiUserInfoStatus == USER_INFO_ERASED) {
            SetState(task, WIFI_USER_INFO_ERASED);
        } else {
            SetState(task, WIFI_ESRB_NOTICE);
        }
        gWifiUserInfoStatus = 0;
    }
    Wifi_SetLoginCallback(Wifi_GetSession(), Ov004_OnLogin);
    Wifi_SetValueCallback(Wifi_GetSession(), Ov004_GetWifiCallbackValue);
    Wifi_SetRatingCallback(Wifi_GetSession(), Ov004_RateOpponent);
    return 0;
}
