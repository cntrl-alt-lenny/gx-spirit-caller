#include "ov004_wifi_task.h"

extern int func_ov004_021d3cfc(void);
extern int data_020fe388;                   /* was the Wi-Fi memory of the console correct? */
#define USER_INFO_ERASED 3

int Ov004_InitWifiTask(WifiTask *task) {
    Ov004_SetWifiTask(task);
    if (func_020455d0() == INTERNET_CONNECTED) {
        if ((func_02032638()->flags & SESSION_LOGGED_IN) ? 1 : 0) {
            SetState(task, WIFI_SEARCH_MENU);
        } else {
            SetState(task, WIFI_START_LOGIN);
        }
    } else {
        Ov004_LoadUserInfo(task);
        if (data_020fe388 < 0) {
            func_02093b08();
            return -1;
        }
        if (data_020fe388 == USER_INFO_ERASED) {
            SetState(task, WIFI_USER_INFO_ERASED);
        } else {
            SetState(task, WIFI_ESRB_NOTICE);
        }
        data_020fe388 = 0;
    }
    func_02032fc8(func_02032638(), Ov004_OnLogin);
    func_02032f74(func_02032638(), (void (*)(void))func_ov004_021d3cfc);
    func_02032f90(func_02032638(), Ov004_RateOpponent);
    return 0;
}
