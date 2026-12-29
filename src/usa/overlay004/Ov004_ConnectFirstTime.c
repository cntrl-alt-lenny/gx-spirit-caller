#include "ov004_wifi_task.h"

#define NAME_LETTERS 22

/* The first connection still polls after a start error. */
void Ov004_ConnectFirstTime(WifiTask *task) {
    int isNew;
    u16 name[NAME_LETTERS];

    isNew = TakeIsNew(task);
    if (isNew) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_CONNECTING),
                         DIALOG_NO_BUTTON);
        if (gSave.nameLanguage == LANGUAGE_JAPANESE) {
            Ov004_ShiftJisToUnicode(gSave.name, name);
        } else {
            Ov004_Cp1252ToUnicode(gSave.name, name);
        }
        Wifi_SetPlayerName(Wifi_GetSession(), name);
        if (Wifi_StartConnection(Wifi_GetSession(), 1) < 0) {
            SetState(task, WIFI_ERROR);
        }
    }
    if (Wifi_PollConnection(Wifi_GetSession()) != 0) {
        if (Wifi_CaptureConnectionError(Wifi_GetSession()) < 0) {
            SetState(task, WIFI_ERROR);
            return;
        }
        SetState(task, WIFI_START_LOGIN);
    }
}
