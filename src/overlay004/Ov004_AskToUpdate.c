#include "ov004_wifi_task.h"

int Ov004_AskToUpdate(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_UPDATE), DIALOG_YES_NO);
    }
    flag = IsDialogOpen();
    if (flag) {
        return flag;
    }
    if (CHOICE_NO - gOv004_Dialog.choice) {     /* not CHOICE_NO; a comparison does not match */
        SetState(task, WIFI_FRIEND_CODE_CHANGES);
        return 0;
    }
    SetState(task, WIFI_LEAVE);
    return 0;
}
