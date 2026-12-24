#include "ov004_wifi_task.h"

void Ov004_SayUserInfoSaved(WifiTask *task) {
    if (TakeIsNew(task)) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_SAVED), DIALOG_OK);
    }
    if (IsDialogOpen() != 0) {
        return;
    }
    Ov004_GoOnAfterLogin(task);
}
