#include "../game/wifi_session.h"

/* Each call looks at the next `perFrame` friends, going on with the first after the last. After a
 * call that has reached the last one, the next `interval` calls only wait. */
void Wifi_UpdateFriendWatch(FriendWatch *watch, DwcRecord *friends, int friendCount,
                            int stateMask) {
    if (watch->mode == FRIEND_WATCH_OFF) return;

    if (watch->wait != 0) goto waiting;

    {
        signed char perFrame = watch->perFrame;
        signed char i = 0;
        signed char next = watch->next;

        if (perFrame > 0) {
            do {
                Wifi_RefreshFriendStatus(watch, friends, friendCount, next, stateMask);
                next = (signed char)(next + 1);
                if (friendCount <= next) {
                    next = 0;
                    watch->wait = watch->interval;
                }
                i = (signed char)(i + 1);
            } while (watch->perFrame > i);
        }

        watch->next = next;
        return;
    }

waiting:
    watch->wait = watch->wait - 1;
}
