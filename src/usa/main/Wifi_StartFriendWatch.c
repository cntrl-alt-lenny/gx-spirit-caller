#include "game/friend_watch.h"

void Wifi_StartFriendWatch(FriendWatch *watch, int perFrame, int interval, int flag,
    FriendStatus *status, FriendDetails *details) {
    if (watch->mode != FRIEND_WATCH_OFF) {
        return;
    }
    watch->mode = flag ? FRIEND_WATCH_TEXT : FRIEND_WATCH_DATA;
    watch->next = 0;
    watch->perFrame = perFrame;
    watch->count = 0;
    watch->wait = 0;
    watch->interval = interval;
    watch->status = status;
    watch->details = details;
}
