/* USA: the session flags are at 0xeac, eight bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

void Ov004_Disconnect(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_DISCONNECTING),
                         DIALOG_NO_BUTTON);
    }
    if (func_02033470(func_02032638()) == 0) {
        return;
    }
    if ((func_02032638()->flags & SESSION_FRIENDS_CHANGED) ? 1 : 0) {
        Ov004_SaveWifiData(task, SAVE_FRIENDS);
        func_02032638()->flags &= ~SESSION_FRIENDS_CHANGED;
    }
    Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_DISCONNECTED), DIALOG_OK);
    SetState(task, WIFI_LEAVE);
}
