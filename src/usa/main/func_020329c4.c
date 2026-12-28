#include "../game/wifi_session.h"

/* The library gets this as DwcFriendsWork.unk58, with the session as the last argument. */
void func_020329c4(int a, int b, int c, int d, void *session) {
    int (*callback)(int, int, int, int) = ((WifiSession *)session)->unkEe0;

    if (callback != 0) {
        callback(a, b, c, d);
    }
}
