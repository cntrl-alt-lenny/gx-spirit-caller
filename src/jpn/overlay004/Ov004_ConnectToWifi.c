#include "ov004_wifi_task.h"

#define NAME_LETTERS 22

int Ov004_ConnectToWifi(WifiTask *task) {
    u16 name[NAME_LETTERS];
    int isDone;

    if (TakeIsNew(task)) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_CONNECTING),
                         DIALOG_NO_BUTTON);
        if (gSave.nameLanguage == LANGUAGE_JAPANESE) {
            Ov004_ShiftJisToUnicode(gSave_Name, name);
        } else {
            Ov004_Cp1252ToUnicode(gSave_Name, name);
        }
        Wifi_SetPlayerName(Wifi_GetSession(), name);
        if (Wifi_StartConnection(Wifi_GetSession(), 1) < 0) {
            SetState(task, WIFI_ERROR);
            return 0;
        }
    }
    isDone = Wifi_PollConnection(Wifi_GetSession());
    if (isDone == 0) {
        return isDone;
    }
    if (Wifi_CaptureConnectionError(Wifi_GetSession()) < 0) {
        SetState(task, WIFI_ERROR);
        return 0;
    }
    SetState(task, WIFI_START_LOGIN);
    return 0;
}
