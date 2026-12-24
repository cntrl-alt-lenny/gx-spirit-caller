#include "ov004_wifi_task.h"

#define NAME_LETTERS 22

int Ov004_ConnectToWifi(WifiTask *task) {
    u16 name[NAME_LETTERS];
    int isDone;

    if (TakeIsNew(task)) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_CONNECTING),
                         DIALOG_NO_BUTTON);
        if (gSave.nameLanguage == LANGUAGE_JAPANESE) {
            Ov004_ShiftJisToUnicode(data_02105989, name);
        } else {
            Ov004_Cp1252ToUnicode(data_02105989, name);
        }
        func_020332a4(func_0203268c(), name);
        if (func_02033318(func_0203268c(), 1) < 0) {
            SetState(task, WIFI_ERROR);
            return 0;
        }
    }
    isDone = func_02033344(func_0203268c());
    if (isDone == 0) {
        return isDone;
    }
    if (func_02033354(func_0203268c()) < 0) {
        SetState(task, WIFI_ERROR);
        return 0;
    }
    SetState(task, WIFI_START_LOGIN);
    return 0;
}
