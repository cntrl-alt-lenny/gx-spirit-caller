#include "ov004_wifi_task.h"

/* Watches the friends while the player looks at the list. */
void Ov004_WaitForFriendChoice(WifiTask *task) {
    int isDone = 0;
    int isNew;
    WifiSession *session;
    ConnectScene *scene;

    isNew = TakeIsNew(task);
    if (isNew) {
        MI_CpuFill8(task->status, 0, sizeof(task->status));
        Wifi_StartFriendWatch(&task->watch, 8, 30, 0, task->status, task->details);
        task->unk261 = 0;
        task->friend = 0;
        task->unk262 = 0;
    }
    session = Wifi_GetSession();
    Wifi_UpdateFriendWatch(&task->watch, session->friends, session->friendCount, 0x6e);
    scene = &gOv004_Scene;
    if (scene->chosen >= 0) {
        FriendStatus *status = &task->watch.status[(s8)scene->chosen];
        int isWaiting;

        if (status->state == FRIEND_WAITS && status->playerCount < status->maxPlayers) {
            isWaiting = 1;
        } else {
            isWaiting = 0;
        }
        if (!isWaiting) {
            scene->chosen = -1;
        } else {
            task->friend = status->friendIndex;
            task->state = WIFI_CONNECT_TO_FRIEND;
            isDone = 1;
            task->isNew = 1;
            task->frame = 0;
        }
    } else if (scene->isWaiting != 0) {
        task->state = WIFI_WAIT_FOR_FRIEND;
        isDone = 1;
        task->isNew = 1;
        task->frame = 0;
    } else if (scene->nextScreen == SCREEN_MENU) {
        task->state = WIFI_SEARCH_MENU;
        isDone = 1;
        task->isNew = 1;
        task->frame = 0;
    }
    if (isDone) {
        Wifi_StopFriendWatch(&task->watch);
    }
}
