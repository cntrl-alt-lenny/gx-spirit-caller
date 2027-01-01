#include "ov004_wifi_task.h"

void Ov004_AskToDisconnect(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_DISCONNECT),
                         DIALOG_YES_NO);
    }
    flag = IsDialogOpen();
    if (flag) {
        return;
    }
    if (CHOICE_NO - gOv004_Dialog.choice) {     /* not CHOICE_NO; a comparison does not match */
        Wifi_LogOut(Wifi_GetSession());
        SetState(task, WIFI_DISCONNECT);
        Ov004_ShowSearchMenu(0);
    } else {
        SetState(task, WIFI_SEARCH_MENU);
    }
}
