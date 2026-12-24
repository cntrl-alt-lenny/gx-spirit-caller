#include "ov004_wifi_task.h"

int Ov004_SayUserInfoErased(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_ERASED),
                         DIALOG_OK | DIALOG_SECOND_LOOK);
    }
    flag = IsDialogOpen();
    if (flag) {
        return flag;
    }
    SetState(task, WIFI_ESRB_NOTICE);
    return 0;
}
