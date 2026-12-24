#include "ov004_wifi_task.h"

/* Shows the error. How bad it is decides where to go on. */
void Ov004_HandleError(WifiTask *task) {
    ConnectScene *scene = &gOv004_Scene;
    int type, code, flag;

    flag = TakeIsNew(task);
    if (flag) {
        type = func_0203354c(func_0203268c());
        code = func_02033544(func_0203268c());
        task->errorText = func_02034114(type, code);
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
    if (func_02034160(task->errorText) != 0) {
        func_02033488(func_0203268c());
        SetState(task, WIFI_LEAVE);
    } else {
        if (scene->screen == SCREEN_LIST) {
            scene->chosen = -1;
        }
        gSharedState.opponentFriend = -1;
        Ov004_ClosePanel(PLAYER_SELF);
        Ov004_ClosePanel(PLAYER_OPPONENT);
        switch (func_0203354c(func_0203268c())) {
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
    func_02033554(func_0203268c());
}
