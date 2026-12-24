#include "ov004_wifi_task.h"

int Ov004_SayFriendCodeChanges(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_NEW_FRIEND_CODE), DIALOG_OK);
    }
    flag = IsDialogOpen();
    if (flag) {
        return flag;
    }
    SetState(task, WIFI_ASK_AGAIN_TO_UPDATE);
    return 0;
}
