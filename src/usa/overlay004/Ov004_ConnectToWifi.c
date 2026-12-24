#include "ov004_wifi_task.h"

#define NAME_LETTERS 22

int Ov004_ConnectToWifi(WifiTask *task) {
    u16 name[NAME_LETTERS];
    int isDone;

    if (TakeIsNew(task)) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_CONNECTING),
                         DIALOG_NO_BUTTON);
        if (gSave.nameLanguage == LANGUAGE_JAPANESE) {
            Ov004_ShiftJisToUnicode(data_021058a9, name);
        } else {
            Ov004_Cp1252ToUnicode(data_021058a9, name);
        }
        func_02033250(func_02032638(), name);
        if (func_020332c4(func_02032638(), 1) < 0) {
            SetState(task, WIFI_ERROR);
            return 0;
        }
    }
    isDone = func_020332f4(func_02032638());
    if (isDone == 0) {
        return isDone;
    }
    if (func_02033304(func_02032638()) < 0) {
        SetState(task, WIFI_ERROR);
        return 0;
    }
    SetState(task, WIFI_START_LOGIN);
    return 0;
}
