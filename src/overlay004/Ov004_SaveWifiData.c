#include "ov004_wifi_task.h"

int Ov004_SaveWifiData(WifiTask *task, int parts) {
    Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
    if (parts & SAVE_USER_INFO) {
        Wifi_GetUserRecord(Wifi_GetSession(), &gSave_DwcUserData);
        Save_Write();
        if (Save_HasError() != 0) {
            return -1;
        }
    }
    if (parts & SAVE_FRIENDS) {
        Ov004_MergeFriends(0);
        Save_WriteFriends(gOv004_Scene.friends);
        gOv004_Scene.friendsChanged = 0;
        if (Save_HasError() != 0) {
            return -1;
        }
    }
    Ov004_CloseDialog(&gOv004_Dialog);
    return 0;
}
