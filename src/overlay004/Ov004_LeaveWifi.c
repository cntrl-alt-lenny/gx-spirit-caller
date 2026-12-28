#include "ov004_wifi_task.h"

void Ov004_LeaveWifi(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        Wifi_RequestLinkTaskStop();
    }
    flag = IsDialogOpen();
    if (flag) {
        return;
    }
    Ov004_MergeFriends(0);
    if (gOv004_Scene.needsNewName != 0) {
        Ov004_SetNextScreen(SCREEN_NAME);
    } else {
        Ov004_SetNextScreen(SCREEN_LEAVE);
    }
    Task_EndNode(&task->node);
}
