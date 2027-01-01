#include "ov004_wifi_task.h"

int Ov004_AskToConnect(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        gOv004_Scene.nextScreen = SCREEN_MENU;
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_CONNECT), DIALOG_YES_NO);
    }
    flag = IsDialogOpen();
    if (flag) {
        return flag;
    }
    if (CHOICE_NO - gOv004_Dialog.choice) {     /* not CHOICE_NO; a comparison does not match */
        SetState(task, WIFI_CONNECT);
        return 0;
    }
    SetState(task, WIFI_LEAVE);
    return 0;
}
