#include "../game/ov004_strings.h"
#include "ov004_wifi_task.h"

#define VERSION_US 1

/* "ESRB Notice: Game Experience May Change During Online Play"; only in the American game. */
int Ov004_ShowEsrbNotice(WifiTask *task) {
    int flag;

    if (TakeIsNew(task) != 0 && gSharedState.version == VERSION_US) {
        Text_SetWidthModeForLanguage(LANGUAGE_ENGLISH);
        Ov004_OpenDialog(&gOv004_Dialog, gOv004_EsrbNotice, DIALOG_OK | DIALOG_SECOND_LOOK);
        Text_SetWidthModeForLanguage(gSave.language);
    }
    flag = IsDialogOpen();
    if (flag) {
        return flag;
    }
    if (Wifi_CheckOrResetUserProfile(Wifi_GetSession()) == 1) {
        SetState(task, WIFI_CHECK_CONSOLE);
        return 0;
    } else {
        SetState(task, WIFI_ASK_TO_SAVE);
        return 0;
    }
}
