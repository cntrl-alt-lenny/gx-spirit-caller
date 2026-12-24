#include "ov004_wifi_task.h"

#define GAME_CODE 0x4159584a                /* "AYXJ" */

/* Gives the saved user data and friends to the session. New user data are saved first. */
int Ov004_LoadUserInfo(WifiTask *task) {
    ConnectScene *scene = &gOv004_Scene;
    int i;

    if (func_02033048(&data_02105a90, GAME_CODE) == 1) {
        char *text = GameText_Get(TEXT_SAVING);

        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_AT_ONCE);
        Save_Write();
        if (Save_HasError() != 0) {
            return -1;
        }
        Ov004_CloseDialog(&gOv004_Dialog);
    }
    func_02032e38(func_02032638(), &data_02105a90);
    {
        Friend *friend = scene->friends;

        for (i = 0; i < MAX_FRIENDS; i++) {
            func_02032ea8(func_02032638(), i, &friend->key);
            friend++;
        }
    }
    return 0;
}
