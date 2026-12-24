/* JPN: friends is at 0x0220efc8, 0x260 bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

/* The number of the opponent's record, or -1. The caller's record is not used. */
int Ov004_FindFriend(Friend *unused) {
    int i;
    Friend *friend = gOv004_Scene.friends;
    ConnectScene *scene = &gOv004_Scene;

    for (i = 0; i < MAX_FRIENDS; i++, friend++) {
        if (DWC_IsEqualFriendData(&scene->opponent, friend)) {
            return i;
        }
    }
    return -1;
}
