#include "ov004_wifi_task.h"

int Ov004_SayNoFriends(WifiTask *task) {
    int isOpen;

    if (TakeIsNew(task)) {
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_NO_FRIENDS),
                         DIALOG_OK | DIALOG_SECOND_LOOK);
    }
    isOpen = gOv004_Dialog.state != DIALOG_CLOSED;
    if (isOpen) {
        return isOpen;
    }
    SetState(task, WIFI_SEARCH_MENU);
    return 0;
}
