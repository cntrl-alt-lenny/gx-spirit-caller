/* USA: the session flags are at 0xeac, eight bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

/* Lets friends connect, until one comes or the player goes back to the menu. */
void Ov004_WaitForFriend(WifiTask *task) {
    int isNew;
    ConnectScene *scene;

    isNew = TakeIsNew(task);
    if (isNew) {
        task->isMatching = 0;
    }
    if (task->isMatching == 0) {
        task->isMatching = func_02033720(func_02032638(), 2);
    }
    scene = &gOv004_Scene;
    if ((gOv004_Scene.isWaiting == 0 || scene->nextScreen == SCREEN_MENU) &&
        func_020337ac(func_02032638()) != 0) {
        return;
    }
    if (task->isMatching == 0) {
        return;
    }
    if (((func_02032638()->flags & SESSION_MATCH_ENDED) ? 1 : 0) != 1) {
        return;
    }
    if (((func_02032638()->flags & SESSION_MATCH_FOUND) ? 1 : 0) == 1) {
        func_020337b8(func_02032638(), 1);
        SetState(task, WIFI_EXCHANGE);
    } else if (scene->nextScreen == SCREEN_MENU) {
        SetState(task, WIFI_SEARCH_MENU);
    } else {
        SetState(task, WIFI_CHOOSE_FRIEND);
    }
}
