#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The callback for a friend's status; ignores the location. */
void Wifi_UpdateFriendOnlineFlag(int idx, int status, char *location) {
    LinkTask *f = Wifi_GetLinkTask();

    if (f == 0) {
        return;
    }
    if (status != 0) {
        f->friendOnline[idx / 32] |= 1 << (idx % 32);
    } else {
        f->friendOnline[idx / 32] &= ~(1 << (idx % 32));
    }
}
