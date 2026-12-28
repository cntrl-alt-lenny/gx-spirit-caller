#include "ov004_wifi_task.h"

/* Shows the error. How bad it is decides where to go on. */
void Ov004_HandleError(WifiTask *task) {
    ConnectScene *scene = &gOv004_Scene;
    int type, code, flag;

    flag = TakeIsNew(task);
    if (flag) {
        type = Wifi_GetErrorType(Wifi_GetSession());
        code = Wifi_GetErrorCode(Wifi_GetSession());
        task->errorText = Wifi_FindErrorText(type, code);
        if (scene->isLeaving != 0) {
            Ov004_CloseDialog(&gOv004_Dialog);
            scene->isLeaving = 0;
        } else {
            Ov004_ShowError(task, code, 0, task->errorText, 0);
        }
    }
    flag = IsDialogOpen();
    if (flag) {
        return;
    }
    if (Wifi_ShouldLogOutForError(task->errorText) != 0) {
        Wifi_LogOut(Wifi_GetSession());
        SetState(task, WIFI_LEAVE);
    } else {
        if (scene->screen == SCREEN_LIST) {
            scene->chosen = -1;
        }
        gSharedState.opponentFriend = -1;
        Ov004_ClosePanel(PLAYER_SELF);
        Ov004_ClosePanel(PLAYER_OPPONENT);
        switch (Wifi_GetErrorType(Wifi_GetSession())) {
        case 0:
            SetState(task, WIFI_SEARCH_MENU);
            break;
        case 1:
        case 2:
            SetState(task, WIFI_SEARCH_MENU);
            break;
        case 3:
            SetState(task, WIFI_DISCONNECT);
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            SetState(task, WIFI_LEAVE);
            break;
        case 7:
            SetState(task, WIFI_FATAL_ERROR);
            break;
        }
    }
    Wifi_CleanUpAndClearError(Wifi_GetSession());
}
