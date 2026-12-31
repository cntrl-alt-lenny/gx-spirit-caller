#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

/* Wifi_HandleLoginResult installs both callbacks together. */
int DwcFriends_SetCallbackPair(void (*firstFriendCallback)(int, int, void *, int),
    void (*secondFriendCallback)(int, int, int, int, void *)) {
    if (!gDwcFriends) {
        return 0;
    }
    gDwcFriends->firstFriendCallback = firstFriendCallback;
    gDwcFriends->secondFriendCallback = secondFriendCallback;
    return 1;
}
