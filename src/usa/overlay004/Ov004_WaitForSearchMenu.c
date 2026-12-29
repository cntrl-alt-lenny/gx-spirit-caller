#include "ov004_wifi_task.h"

/* The menu of the scene decides. After a duel of a match the next one follows at once. */
void Ov004_WaitForSearchMenu(WifiTask *task) {
    ConnectScene *scene;
    FriendIntroduction text;

    if (TakeIsNew(task)) {
        text.nameLanguage = gSave.nameLanguage;
        strcpy(text.name, gSave.name);
        text.looks = gSave.looks;
        DwcFriends_SetEncodedLocation(&text, sizeof(text));
        if (gOv004_Scene.nextScreen == SCREEN_LIST) {
            SetState(task, WIFI_CHOOSE_FRIEND);
            return;
        }
        if (Ov004_IsMatchRunning() != 0) {
            SetState(task, WIFI_EXCHANGE_FOR_NEXT_DUEL);
            return;
        }
        if (gSharedState.opponentFriend >= 0) {
            SetState(task, WIFI_EXCHANGE);
            return;
        }
        Ov004_ShowSearchMenu(1);
    }
    if (Ov004_IsSearchMenuDone() == 0) {
        return;
    }
    scene = &gOv004_Scene;
    if (scene->chosen == SEARCH_MENU_SEARCH) {
        SetState(task, WIFI_SEARCH);
    }
    if (scene->chosen == SEARCH_MENU_FRIEND) {
        if (Wifi_CountFriends(Wifi_GetSession()) > 0) {
            SetState(task, WIFI_CHOOSE_FRIEND);
            Ov004_SetNextScreen(SCREEN_LIST);
        } else {
            SetState(task, WIFI_NO_FRIENDS);
        }
    } else if (scene->chosen == SEARCH_MENU_DECK) {
        SetState(task, WIFI_LEAVE_FOR_DUEL_OR_DECK);
    }
    if (scene->chosen < 0) {
        SetState(task, WIFI_ASK_TO_DISCONNECT);
    }
}
