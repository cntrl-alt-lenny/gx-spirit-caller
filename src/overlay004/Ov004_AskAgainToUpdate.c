#include "ov004_wifi_task.h"

int Ov004_AskAgainToUpdate(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_UPDATE_AGAIN),
                         DIALOG_YES_NO);
    }
    flag = IsDialogOpen();
    if (flag) {
        return flag;
    }
    if (CHOICE_NO - gOv004_Dialog.choice) {     /* not CHOICE_NO; a comparison does not match */
        Wifi_ResetUserRecord(Wifi_GetSession());
        SetState(task, WIFI_CONNECT_FIRST_TIME);
        return 0;
    }
    SetState(task, WIFI_USER_INFO_DIFFERS);
    return 0;
}
