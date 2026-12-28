#include "../game/wifi_session.h"

/* The index of the friend's entry in FriendWatch.status, or -1. The original counts in a signed
 * char. */
int Wifi_FindEntryIndexByByteKey(FriendWatch *watch, int friendIndex) {
    FriendStatus *status = watch->status;
    signed char count = watch->count;
    signed char i = 0;
    if (count <= 0) goto fail;
    for (;;) {
        if (friendIndex == status->friendIndex) return i;
        i++;
        status++;
        if (!(count > i)) goto fail;
    }
fail:
    return -1;
}
