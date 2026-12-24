/* JPN: the session flags are at 0xeac, eight bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

/* Waits until the library has brought the friends up to date. */
void Ov004_UpdateFriends(WifiTask *task) {
    if (TakeIsNew(task)) {
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_UPDATING_FRIENDS), DIALOG_NO_BUTTON);
    }
    if ((func_02032638()->flags & SESSION_UPDATES_FRIENDS) ? 1 : 0) {
        return;
    }
    if ((func_02032638()->flags & SESSION_FRIENDS_CHANGED) ? 1 : 0) {
        Ov004_SaveWifiData(task, SAVE_FRIENDS);
        func_02032638()->flags &= ~SESSION_FRIENDS_CHANGED;
        SetState(task, WIFI_FORMAT_FRIEND_CODE);
    } else {
        SetState(task, WIFI_FORMAT_FRIEND_CODE);
    }
    Ov004_CloseDialog(&gOv004_Dialog);
}
