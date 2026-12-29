#include "../game/ov004_strings.h"
#include "ov004_wifi_task.h"

/* An error with a friend does not end the connection: back to the menu. */
void Ov004_ShowFriendError(WifiTask *task) {
    char *text;

    switch (Wifi_GetError(Wifi_GetSession())) {
    case ERROR_FRIEND_10:
        Ov004_OpenDialog(&gOv004_Dialog, gOv004_NoText, DIALOG_OK | DIALOG_SECOND_LOOK);
        break;
    case ERROR_FRIEND_11:
        text = GameText_Get(TEXT_FRIEND_NOT_CONNECTED);
        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_OK | DIALOG_SECOND_LOOK);
        break;
    case ERROR_FRIEND_12:
        text = GameText_Get(TEXT_FRIEND_NOT_CONNECTED);
        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_OK | DIALOG_SECOND_LOOK);
        break;
    case ERROR_FRIEND_FULL:
        text = GameText_Get(TEXT_FRIEND_HAS_TOO_MANY);
        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_OK | DIALOG_SECOND_LOOK);
        break;
    default:
        break;
    }
    SetState(task, WIFI_WAIT_THEN_MENU);
    Wifi_CleanUpAndClearError(Wifi_GetSession());
}
