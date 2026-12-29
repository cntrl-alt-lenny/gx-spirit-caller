#include "../game/wifi_session.h"

/* The index of the friend's entry in FriendWatch.status, or -1. The original counts in a signed
 * char. */
int Wifi_FindEntryIndexByByteKey(FriendWatch *watch, int friendIndex) {
    FriendStatus *status = watch->status;
    signed char count = watch->count;
    signed char i = 0;

    while (i < count) {
        if (friendIndex == status->friendIndex) {
            return i;
        }
        i++;
        status++;
    }
    return -1;
}
