#include "ov004_wifi_task.h"

extern int func_ov004_021d3ddc(void);
extern int gWifiUserInfoStatus;                   /* was the Wi-Fi memory of the console correct? */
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
    func_02032fc8(Wifi_GetSession(), func_ov004_021d3ddc);
    Wifi_SetRatingCallback(Wifi_GetSession(), Ov004_RateOpponent);
    return 0;
}
