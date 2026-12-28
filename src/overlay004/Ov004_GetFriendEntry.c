#include "ov004_wifi_task.h"

static inline int IsWaiting(FriendStatus *status) {
    if (status->state == FRIEND_WAITS && status->playerCount < status->maxPlayers) {
        return 1;
    }
    return 0;
}

/* Fills a row of the list, and keeps what the friend's console said. Returns 0 for no friend. */
int Ov004_GetFriendEntry(int index, ListRow *row) {
    ConnectScene *scene;
    int friend;
    FriendStatus *status;
    int state;
    int isWaiting;

    if (gOv004_WifiTask == 0) {
        return 0;
    }
    status = &gOv004_WifiTask->watch.status[(s8)index];
    state = status->state;
    isWaiting = IsWaiting(status);
    if (isWaiting) {
        if (row) {
            row->kind = ROW_FREE;
        }
    } else {
        if (state == FRIEND_OFFLINE) {
            if (row) {
                Fill32(0, row, sizeof(ListRow));
            }
            return 0;
        }
        if (row) {
            row->kind = ROW_STANDBY;
            if (state == FRIEND_BUSY) {
                row->kind = ROW_BUSY;
            }
        }
    }
    if (row) {
        WifiTask *task;

        friend = gOv004_WifiTask->status[index].friendIndex;
        scene = &gOv004_Scene;
        Ov004_MergeFriends(0);
        task = gOv004_WifiTask;
        if (task->details[index].size) {
            FriendDetails *details = &task->details[index];

            scene->friendsChanged = scene->friends[friend].looks == 0;
            scene->friends[friend].nameLanguage = details->text.nameLanguage;
            scene->friends[friend].looks = details->text.looks;
            strcpy(scene->friends[friend].name, details->text.name);
        }
        row->language = scene->friends[friend].nameLanguage;
        row->looks = scene->friends[friend].looks;
        strcpy((char *)row->name.text, scene->friends[friend].name);
    }
    return 1;
}
