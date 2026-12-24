#include "ov004_wifi_task.h"

#define NAME_LETTERS 22

/* The same as Ov004_ConnectToWifi. */
void Ov004_ConnectFirstTime(WifiTask *task) {
    int isNew;
    u16 name[NAME_LETTERS];

    isNew = TakeIsNew(task);
    if (isNew) {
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
        }
    }
    if (func_02033344(func_0203268c()) != 0) {
        if (func_02033354(func_0203268c()) < 0) {
            SetState(task, WIFI_ERROR);
            return;
        }
        SetState(task, WIFI_START_LOGIN);
    }
}
