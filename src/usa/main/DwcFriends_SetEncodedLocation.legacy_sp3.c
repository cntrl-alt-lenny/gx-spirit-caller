#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "game/friend_watch.h"

#include "../game/dwc_session.h"
extern int Dwc_EncodeBase64Variant(const void *data, unsigned int len, char *dst, unsigned int capacity);

int DwcFriends_SetEncodedLocation(FriendIntroduction *text, int size) {
    char buf[0x100];
    int n;
    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    n = Dwc_EncodeBase64Variant(text, size, buf, 0xff);
    if (n == -1) {
        return 0;
    }
    buf[n] = 0;
    return DwcFriends_SetPresence(-1, 0, buf) == 0;
}
