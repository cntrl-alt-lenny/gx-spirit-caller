#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* A friend has accepted too: the records are to be saved, and the game is told. */
void Wifi_HandleFriendConfirmed(int friendIndex, WifiSession *session) {
    session->flags |= SESSION_FRIENDS_CHANGED;
    if (session->buddyCallback != 0) {
        session->buddyCallback(friendIndex);
    }
}
