#include "game/friend_watch.h"

void Wifi_StopFriendWatch(FriendWatch *watch) {
    if (watch->mode != FRIEND_WATCH_OFF) {
        watch->mode = FRIEND_WATCH_OFF;
    }
}
