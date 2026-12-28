#include "ov004_wifi_task.h"

void Ov004_ConnectToFriend(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_CONNECTING_TO_FRIEND), DIALOG_CANCEL);
        task->isMatching = 0;
    }
    if (task->isMatching == 0) {
        task->isMatching = Wifi_JoinFriend(Wifi_GetSession(), task->friend);
    }
    Ov004_CheckMatching(task);
}
