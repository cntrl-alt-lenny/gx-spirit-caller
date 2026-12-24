/* JPN: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "ov004_wifi_task.h"

void Ov004_LeaveWifi(WifiTask *task) {
    int flag;

    flag = TakeIsNew(task);
    if (flag) {
        func_020346ec();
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
    func_02031cb8(task);
}
