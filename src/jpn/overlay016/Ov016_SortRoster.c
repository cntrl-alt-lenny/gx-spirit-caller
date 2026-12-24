#include "../game/ov016_core.h"

/* Counts the friends and sorts them. */
void Ov016_SortRoster(void) {
    FriendMenuData *data = &gOv016_SceneState;
    int count;

    for (count = 0; count < MAX_FRIENDS; count++) {
        if (data->friends[count].isUsed == 0) {
            break;
        }
    }
    Ov016_SortFriends(gOv016_Friends, count);
}
