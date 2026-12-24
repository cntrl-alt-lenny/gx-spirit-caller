#include "ov004_wifi_task.h"

extern int func_ov004_021d3ddc(void);
extern int data_020fe468;                   /* was the Wi-Fi memory of the console correct? */
#define USER_INFO_ERASED 3

int Ov004_InitWifiTask(WifiTask *task) {
    Ov004_SetWifiTask(task);
    if (func_02045678() == INTERNET_CONNECTED) {
        if ((func_0203268c()->flags & SESSION_LOGGED_IN) ? 1 : 0) {
            SetState(task, WIFI_SEARCH_MENU);
        } else {
            SetState(task, WIFI_START_LOGIN);
        }
    } else {
        Ov004_LoadUserInfo(task);
        if (data_020fe468 < 0) {
            func_02093bfc();
            return -1;
        }
        if (data_020fe468 == USER_INFO_ERASED) {
            SetState(task, WIFI_USER_INFO_ERASED);
        } else {
            SetState(task, WIFI_ESRB_NOTICE);
        }
        data_020fe468 = 0;
    }
    func_0203301c(func_0203268c(), Ov004_OnLogin);
    func_02032fc8(func_0203268c(), (void (*)(void))func_ov004_021d3ddc);
    func_02032fe4(func_0203268c(), Ov004_RateOpponent);
    return 0;
}
