/* JPN: the friends and count are at 0xe74 and 0xea4, eight bytes earlier than in EUR. */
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
        func_02033bdc(&task->watch, 8, 30, 0, task->status, task->details);
        task->unk261 = 0;
        task->friend = 0;
        task->unk262 = 0;
    }
    session = func_02032638();
    func_02033c24(&task->watch, session->friends, session->friendCount, 0x6e);
    scene = &gOv004_Scene;
    if (scene->chosen >= 0) {
        FriendStatus *status = &task->watch.status[(s8)scene->chosen];
        int isWaiting;

        if (status->state == FRIEND_WAITS && status->players < status->maxPlayers) {
            isWaiting = 1;
        } else {
            isWaiting = 0;
        }
        if (!isWaiting) {
            scene->chosen = -1;
        } else {
            task->friend = status->friend;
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
        func_02033cd8(&task->watch);
    }
}
